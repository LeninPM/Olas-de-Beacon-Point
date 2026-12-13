// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "World/OlasCheckpoint.h"
#include "World/CheckpointManager.h"
#include "Player/OlasPlayerCharacter.h"

#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "Kismet/GameplayStatics.h"

AOlasCheckpoint::AOlasCheckpoint()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerVolume"));
	TriggerVolume->SetBoxExtent(FVector(150.f, 150.f, 100.f));
	TriggerVolume->SetCollisionProfileName(TEXT("Trigger"));
	SetRootComponent(TriggerVolume);

	RespawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("RespawnPoint"));
	RespawnPoint->SetupAttachment(TriggerVolume);
#if WITH_EDITORONLY_DATA
	RespawnPoint->ArrowColor = FColor::Green;   // Solo cosmetico en el editor.
#endif
}

void AOlasCheckpoint::BeginPlay()
{
	Super::BeginPlay();
	TriggerVolume->OnComponentBeginOverlap.AddDynamic(this, &AOlasCheckpoint::HandleBeginOverlap);
}

FTransform AOlasCheckpoint::GetRespawnTransform() const
{
	// Usamos la flecha para posicion + rotacion; sin roll ni pitch (el jugador reaparece de pie).
	FTransform T = RespawnPoint->GetComponentTransform();
	FRotator R = T.Rotator();
	R.Pitch = 0.f;
	R.Roll = 0.f;
	T.SetRotation(R.Quaternion());
	return T;
}

void AOlasCheckpoint::HandleBeginOverlap(
	UPrimitiveComponent* /*OverlappedComp*/, AActor* OtherActor, UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/, bool /*bFromSweep*/, const FHitResult& /*SweepResult*/)
{
	if (bOneShot && bAlreadyActivated)
	{
		return;
	}

	if (!Cast<AOlasPlayerCharacter>(OtherActor))
	{
		return;
	}

	if (AOlasCheckpointManager* Manager =
		Cast<AOlasCheckpointManager>(UGameplayStatics::GetActorOfClass(this, AOlasCheckpointManager::StaticClass())))
	{
		Manager->SetActiveCheckpoint(this);
		bAlreadyActivated = true;
		UE_LOG(LogTemp, Log, TEXT("[Olas] Checkpoint activado: %s"), *CheckpointId.ToString());
	}
}
