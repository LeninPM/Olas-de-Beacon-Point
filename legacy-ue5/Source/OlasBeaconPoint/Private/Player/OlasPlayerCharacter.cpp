// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Player/OlasPlayerCharacter.h"

#include "Components/StaminaComponent.h"
#include "Components/SanityComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

#include "Components/InputComponent.h"
#include "Engine/Engine.h" // GEngine (lecturas de debug en pantalla)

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

	// Input LEGACY (Axis/Action). Los nombres se mapean a teclas en Config/DefaultInput.ini.
	// Ventaja: funciona apenas compila, sin crear ningun asset en el editor.
	PlayerInputComponent->BindAxis("MoveForward", this, &AOlasPlayerCharacter::Input_MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AOlasPlayerCharacter::Input_MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AOlasPlayerCharacter::Input_SprintStart);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AOlasPlayerCharacter::Input_SprintStop);
	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &AOlasPlayerCharacter::Input_CrouchToggle);
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AOlasPlayerCharacter::Input_Interact);
	PlayerInputComponent->BindAction("HoldBreath", IE_Pressed, this, &AOlasPlayerCharacter::Input_HoldBreathStart);
	PlayerInputComponent->BindAction("HoldBreath", IE_Released, this, &AOlasPlayerCharacter::Input_HoldBreathStop);
}

void AOlasPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsAlive)
	{
		UpdateMovementSpeed();
		UpdateBreath(DeltaSeconds);
		UpdateNoise(DeltaSeconds);
	}

	if (bShowDebugReadout)
	{
		DrawDebugReadout();
	}
}

// ----------------------------------------------------------------- Input -----

void AOlasPlayerCharacter::Input_MoveForward(float Value)
{
	// Con bUseControllerRotationYaw = true, el forward del actor sigue a donde miras
	// (solo yaw, sin pitch) -> avanzar no te hace "volar" al mirar arriba.
	if (bIsAlive && Value != 0.f)
	{
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void AOlasPlayerCharacter::Input_MoveRight(float Value)
{
	if (bIsAlive && Value != 0.f)
	{
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void AOlasPlayerCharacter::Input_SprintStart()
{
	bWantsToSprint = true;
}

void AOlasPlayerCharacter::Input_SprintStop()
{
	bWantsToSprint = false;
}

void AOlasPlayerCharacter::Input_CrouchToggle()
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

void AOlasPlayerCharacter::Input_Interact()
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

void AOlasPlayerCharacter::Input_HoldBreathStart()
{
	if (!bIsAlive) return;
	bIsHoldingBreath = true;
	BreathTimer = MaxBreathHoldSeconds;
}

void AOlasPlayerCharacter::Input_HoldBreathStop()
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

void AOlasPlayerCharacter::DrawDebugReadout()
{
	if (!GEngine) return;

	const int32 StamPct = Stamina ? FMath::RoundToInt(Stamina->GetNormalized() * 100.f) : 0;
	const int32 SanPct  = Sanity  ? FMath::RoundToInt(Sanity->GetNormalized()  * 100.f) : 0;

	// Clave fija por linea -> se refresca en su sitio cada frame (no hace spam).
	auto Line = [](int32 Key, const FColor& Color, const FString& Text)
	{
		GEngine->AddOnScreenDebugMessage(Key, 1.5f, Color, Text);
	};

	Line(1, bIsAlive ? FColor::Green : FColor::Red,
		FString::Printf(TEXT("Estado: %s"), bIsAlive ? TEXT("VIVO") : TEXT("MUERTO")));

	Line(2, FColor::Cyan,
		FString::Printf(TEXT("Stamina: %d%%%s"), StamPct,
			(Stamina && Stamina->IsExhausted()) ? TEXT("  (AGOTADO)") : TEXT("")));

	Line(3, FColor::Purple,
		FString::Printf(TEXT("Sanidad: %d%%"), SanPct));

	Line(4, FColor::White,
		FString::Printf(TEXT("Sprint:%s  Agachado:%s  Aguanta-aire:%s  Ruido:%s"),
			IsSprinting()      ? TEXT(" SI") : TEXT(" no"),
			bIsCrouched        ? TEXT(" SI") : TEXT(" no"),
			bIsHoldingBreath   ? TEXT(" SI") : TEXT(" no"),
			IsMakingNoise()    ? TEXT(" SI") : TEXT(" no")));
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
