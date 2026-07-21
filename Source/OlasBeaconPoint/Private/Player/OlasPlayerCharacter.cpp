// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Player/OlasPlayerCharacter.h"

#include "Components/StaminaComponent.h"
#include "Components/SanityComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"

#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Hearing.h"

AOlasPlayerCharacter::AOlasPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// --- Capsula del jugador ---
	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);

	// --- Camara en primera persona, a la altura de los ojos, atada a la capsula ---
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// En FPS la malla no debe rotar la vista; el control mueve la camara/yaw.
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	// --- Movimiento ---
	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = false;
	Move->NavAgentProps.bCanCrouch = true;
	Move->MaxWalkSpeed = WalkSpeed;
	Move->MaxWalkSpeedCrouched = CrouchSpeed;
	Move->BrakingDecelerationWalking = 2048.f;
	Move->GravityScale = 1.5f; // Caidas un poco mas "pesadas"/rapidas para la tension

	// --- Componentes de gameplay (composicion) ---
	Stamina = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));
	Sanity = CreateDefaultSubobject<USanityComponent>(TEXT("SanityComponent"));

	// --- Fuente de estimulos para la IA de las criaturas ---
	PerceptionSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("PerceptionSource"));
}

void AOlasPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Registrar el mapping context de Enhanced Input para el jugador local.
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	// Registrar los sentidos por los que las criaturas pueden percibir al jugador.
	if (PerceptionSource)
	{
		PerceptionSource->RegisterForSense(UAISense_Sight::StaticClass());
		PerceptionSource->RegisterForSense(UAISense_Hearing::StaticClass());
		PerceptionSource->RegisterWithPerceptionSystem();
	}

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AOlasPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC)
	{
		// Si esto ocurre, revisa DefaultInput.ini (DefaultInputComponentClass debe ser EnhancedInputComponent).
		UE_LOG(LogTemp, Error, TEXT("[Olas] PlayerInputComponent no es EnhancedInputComponent."));
		return;
	}

	if (MoveAction)       EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AOlasPlayerCharacter::Input_Move);
	if (LookAction)       EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AOlasPlayerCharacter::Input_Look);
	if (JumpAction)
	{
		EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
	if (SprintAction)
	{
		EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &AOlasPlayerCharacter::Input_SprintStart);
		EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &AOlasPlayerCharacter::Input_SprintStop);
	}
	if (CrouchAction)     EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &AOlasPlayerCharacter::Input_CrouchToggle);
	if (InteractAction)   EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AOlasPlayerCharacter::Input_Interact);
	if (HoldBreathAction)
	{
		EIC->BindAction(HoldBreathAction, ETriggerEvent::Started, this, &AOlasPlayerCharacter::Input_HoldBreathStart);
		EIC->BindAction(HoldBreathAction, ETriggerEvent::Completed, this, &AOlasPlayerCharacter::Input_HoldBreathStop);
	}
}

void AOlasPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bIsAlive)
	{
		return;
	}

	UpdateMovementSpeed();
	UpdateBreath(DeltaSeconds);
	UpdateNoise(DeltaSeconds);
}

// ----------------------------------------------------------------- Input -----

void AOlasPlayerCharacter::Input_Move(const FInputActionValue& Value)
{
	if (!bIsAlive) return;

	const FVector2D Axis = Value.Get<FVector2D>();
	if (Controller && !Axis.IsNearlyZero())
	{
		// Movernos relativo al YAW del control (no al pitch: no volamos al mirar arriba).
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(Forward, Axis.Y);
		AddMovementInput(Right, Axis.X);
	}
}

void AOlasPlayerCharacter::Input_Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AOlasPlayerCharacter::Input_SprintStart(const FInputActionValue& Value)
{
	bWantsToSprint = true;
}

void AOlasPlayerCharacter::Input_SprintStop(const FInputActionValue& Value)
{
	bWantsToSprint = false;
}

void AOlasPlayerCharacter::Input_CrouchToggle(const FInputActionValue& Value)
{
	if (bIsCrouched)
	{
		UnCrouch();
	}
	else
	{
		Crouch();
	}
}

void AOlasPlayerCharacter::Input_Interact(const FInputActionValue& Value)
{
	// Stub de Fase 1: traza hacia adelante para futuros objetos interactuables
	// (puertas, documentos, escondites). La interfaz IInteractable llega en Fase 2.
	if (!bIsAlive || !FirstPersonCamera) return;

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector End = Start + FirstPersonCamera->GetForwardVector() * 200.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		UE_LOG(LogTemp, Verbose, TEXT("[Olas] Interact -> %s"), *GetNameSafe(Hit.GetActor()));
		// TODO (Fase 2): if (Hit.GetActor()->Implements<UOlasInteractable>()) { ... }
	}
}

void AOlasPlayerCharacter::Input_HoldBreathStart(const FInputActionValue& Value)
{
	if (!bIsAlive) return;
	bIsHoldingBreath = true;
	BreathTimer = MaxBreathHoldSeconds;
}

void AOlasPlayerCharacter::Input_HoldBreathStop(const FInputActionValue& Value)
{
	bIsHoldingBreath = false;
}

// --------------------------------------------------------------- Helpers -----

void AOlasPlayerCharacter::UpdateMovementSpeed()
{
	UCharacterMovementComponent* Move = GetCharacterMovement();

	if (bIsCrouched)
	{
		Move->MaxWalkSpeed = CrouchSpeed;
		Stamina->SetSprinting(false);
		return;
	}

	// Solo se esprinta si: el jugador lo pide, hay input de movimiento y queda stamina.
	const bool bHasMoveInput = !GetLastMovementInputVector().IsNearlyZero();
	const bool bCanSprintNow = bWantsToSprint && bHasMoveInput && Stamina->CanSprint();

	Stamina->SetSprinting(bCanSprintNow);
	Move->MaxWalkSpeed = bCanSprintNow ? SprintSpeed : WalkSpeed;
}

void AOlasPlayerCharacter::UpdateBreath(float DeltaSeconds)
{
	if (!bIsHoldingBreath) return;

	BreathTimer -= DeltaSeconds;
	if (BreathTimer <= 0.f)
	{
		// Jadeo forzado: se suelta la respiracion, se emite ruido fuerte y baja la sanidad.
		bIsHoldingBreath = false;
		ReportNoise(RunNoiseLoudness * 1.5f);
		if (Sanity)
		{
			Sanity->DrainSanity(GaspSanityPenalty);
		}
	}
}

void AOlasPlayerCharacter::UpdateNoise(float DeltaSeconds)
{
	if (!IsMakingNoise())
	{
		NoiseAccumulator = 0.f;
		return;
	}

	NoiseAccumulator += DeltaSeconds;
	if (NoiseAccumulator >= NoiseReportInterval)
	{
		NoiseAccumulator = 0.f;
		ReportNoise(RunNoiseLoudness);
	}
}

void AOlasPlayerCharacter::ReportNoise(float Loudness)
{
	UAISense_Hearing::ReportNoiseEvent(
		GetWorld(),
		GetActorLocation(),
		Loudness,
		this,
		/*MaxRange=*/0.f,     // 0 = usa el rango que configure cada criatura oyente
		/*Tag=*/TEXT("PlayerNoise"));
}

bool AOlasPlayerCharacter::IsMakingNoise() const
{
	// Hace ruido si se mueve rapido (sprint) y no esta agachado / escondido / conteniendo aire.
	return IsSprinting() && !bIsCrouched && !bIsHidden && !bIsHoldingBreath;
}

bool AOlasPlayerCharacter::IsSprinting() const
{
	// "Esprintando" = velocidad actual > velocidad de caminar (con margen) y con input.
	return GetVelocity().SizeSquared2D() > FMath::Square(WalkSpeed + 10.f);
}

// ------------------------------------------------------------ Vida/Caida -----

void AOlasPlayerCharacter::OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PrevMovementMode, PreviousCustomMode);

	// Al empezar a caer, guardamos la Z mas alta para medir la altura de caida.
	if (GetCharacterMovement()->IsFalling())
	{
		HighestZWhileFalling = GetActorLocation().Z;
	}
}

void AOlasPlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	const float FallDistance = HighestZWhileFalling - GetActorLocation().Z;
	if (FallDistance > FatalFallHeight)
	{
		KillInstantly(EDeathCause::Fall);
	}
}

void AOlasPlayerCharacter::KillInstantly(EDeathCause Cause)
{
	if (!bIsAlive)
	{
		return; // Idempotente: ya esta muerto.
	}

	bIsAlive = false;
	bWantsToSprint = false;
	bIsHoldingBreath = false;

	// Congelar al jugador: sin movimiento ni input hasta el respawn.
	GetCharacterMovement()->DisableMovement();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DisableInput(PC);
	}

	UE_LOG(LogTemp, Log, TEXT("[Olas] Jugador muerto. Causa: %d"), static_cast<int32>(Cause));
	OnPlayerDied.Broadcast(Cause);
}

void AOlasPlayerCharacter::Revive()
{
	bIsAlive = true;

	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		EnableInput(PC);
	}

	if (Stamina) Stamina->ResetToFull();
	if (Sanity)  Sanity->ResetToFull();

	BreathTimer = 0.f;
	NoiseAccumulator = 0.f;
}
