// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Creatures/OlasCreature.h"
#include "Creatures/Senses/OlasSense.h"
#include "Interfaces/OlasInterfaces.h"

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

bool AOlasCreature::CanSensePlayer(AActor* Target) const
{
	// Delegamos en las estrategias de sentido (Strategy). Basta con que UNO detecte.
	for (const UOlasSense* Sense : Senses)
	{
		if (Sense && Sense->CanDetect(this, Target))
		{
			return true;
		}
	}
	return false;
}

void AOlasCreature::TickBuiltInDetection()
{
	// Trabajamos con AActor* (no la clase concreta del jugador): DIP.
	AActor* Target = UGameplayStatics::GetPlayerPawn(this, 0);

	const bool bSenses = CanSensePlayer(Target);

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
		return; // no activada / no hostil: el contacto no hace nada.
	}

	// Dependemos de la interfaz IOlasMortal, no de la clase del jugador (DIP).
	if (IOlasMortal* Mortal = Cast<IOlasMortal>(OtherActor))
	{
		if (Mortal->IsAlive())
		{
			Mortal->KillInstantly(EDeathCause::CreatureContact);
			OnPlayerCaught(OtherActor);
		}
	}
}
