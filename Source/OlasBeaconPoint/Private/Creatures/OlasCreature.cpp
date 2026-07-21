// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Creatures/OlasCreature.h"
#include "Player/OlasPlayerCharacter.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AOlasCreature::AOlasCreature()
{
	PrimaryActorTick.bCanEverTick = true;

	// Root = hitbox de contacto. El overlap con el jugador es lo que mata.
	ContactHitbox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("ContactHitbox"));
	ContactHitbox->InitCapsuleSize(60.f, 100.f);
	ContactHitbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactHitbox->SetCollisionResponseToAllChannels(ECR_Overlap);
	ContactHitbox->SetGenerateOverlapEvents(true);
	SetRootComponent(ContactHitbox);

	CreatureMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CreatureMesh"));
	CreatureMesh->SetupAttachment(ContactHitbox);
	CreatureMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // La malla no colisiona; la hitbox si.

	// Las criaturas no reciben input de jugador.
	AutoPossessPlayer = EAutoReceiveInput::Disabled;
}

void AOlasCreature::BeginPlay()
{
	Super::BeginPlay();

	ContactHitbox->OnComponentBeginOverlap.AddDynamic(this, &AOlasCreature::HandleContactBeginOverlap);

	// Arrancan dormidas: el WaveManager las activa cuando toca su ola.
	CurrentState = ECreatureState::Dormant;
}

void AOlasCreature::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bActivated && bIsHostile && bUseBuiltInDetection)
	{
		TickBuiltInDetection();
	}
}

// ------------------------------------------------------------ Activacion -----

void AOlasCreature::SetActivated(bool bNewActivated)
{
	if (bActivated == bNewActivated)
	{
		return;
	}

	bActivated = bNewActivated;

	if (bActivated)
	{
		SetCreatureState(ECreatureState::Idle);
		OnActivated();
	}
	else
	{
		SetCreatureState(ECreatureState::Dormant);
		OnDeactivated();
	}
}

// ---------------------------------------------------------------- Estado -----

void AOlasCreature::SetCreatureState(ECreatureState NewState)
{
	if (CurrentState == NewState)
	{
		return;
	}

	const ECreatureState OldState = CurrentState;
	CurrentState = NewState;
	OnStateChanged.Broadcast(OldState, NewState);
}

// ------------------------------------------------------------- Deteccion -----

bool AOlasCreature::CanSensePlayer(AOlasPlayerCharacter* Player) const
{
	if (!Player || !Player->IsAlive())
	{
		return false;
	}
	if (Player->IsHidden())
	{
		// Escondido = invisible para la vista; aun puede delatarse por ruido/olor abajo.
	}

	const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
	const float Distance = ToPlayer.Size();
	const EDetectionSense Senses = static_cast<EDetectionSense>(DetectionSenses);

	// --- Vista ---
	if (EnumHasAnyFlags(Senses, EDetectionSense::Sight) && !Player->IsHidden() && Distance <= SightRange)
	{
		const FVector Forward = GetActorForwardVector();
		const FVector DirToPlayer = ToPlayer.GetSafeNormal();
		const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(SightHalfAngleDegrees));
		if (FVector::DotProduct(Forward, DirToPlayer) >= CosHalfAngle)
		{
			// Linea de vision (que no haya geometria en medio).
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			Params.AddIgnoredActor(Player);
			const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
				Hit, GetActorLocation(), Player->GetActorLocation(), ECC_Visibility, Params);
			if (!bBlocked)
			{
				return true;
			}
		}
	}

	// --- Oido ---: solo si el jugador esta generando ruido.
	if (EnumHasAnyFlags(Senses, EDetectionSense::Hearing) && Player->IsMakingNoise() && Distance <= HearingRange)
	{
		return true;
	}

	// --- Olfato ---: rango corto, atraviesa paredes, ignora sigilo (The Fugitive).
	if (EnumHasAnyFlags(Senses, EDetectionSense::Smell) && Distance <= SmellRange)
	{
		return true;
	}

	return false;
}

void AOlasCreature::TickBuiltInDetection()
{
	AOlasPlayerCharacter* Player =
		Cast<AOlasPlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));

	const bool bSenses = CanSensePlayer(Player);

	// FSM placeholder minimo: detecta -> Chasing, no detecta -> Idle.
	// La logica real (persecucion, busqueda, pathfinding) llega con Behavior Trees.
	if (bSenses && CurrentState != ECreatureState::Chasing)
	{
		SetCreatureState(ECreatureState::Chasing);
	}
	else if (!bSenses && CurrentState == ECreatureState::Chasing)
	{
		SetCreatureState(ECreatureState::Searching);
	}
}

// -------------------------------------------------------- Contacto letal -----

void AOlasCreature::HandleContactBeginOverlap(
	UPrimitiveComponent* /*OverlappedComp*/, AActor* OtherActor, UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/, bool /*bFromSweep*/, const FHitResult& /*SweepResult*/)
{
	if (!bActivated || !bIsHostile)
	{
		return; // Wave 0 / no activada: el contacto no hace nada.
	}

	AOlasPlayerCharacter* Player = Cast<AOlasPlayerCharacter>(OtherActor);
	if (Player && Player->IsAlive())
	{
		Player->KillInstantly(EDeathCause::CreatureContact);
		OnPlayerCaught(Player);
	}
}
