// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "World/CheckpointManager.h"
#include "World/OlasCheckpoint.h"
#include "Player/OlasPlayerCharacter.h"

#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOlasCheckpointManager::AOlasCheckpointManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AOlasCheckpointManager::BeginPlay()
{
	Super::BeginPlay();

	// Guardar la posicion inicial del jugador como fallback de respawn.
	if (AOlasPlayerCharacter* Player = GetPlayer())
	{
		InitialRespawnTransform = Player->GetActorTransform();
		bHasInitialTransform = true;
	}
}

void AOlasCheckpointManager::SetActiveCheckpoint(AOlasCheckpoint* Checkpoint)
{
	if (Checkpoint)
	{
		ActiveCheckpoint = Checkpoint;
	}
}

void AOlasCheckpointManager::HandlePlayerDied(EDeathCause Cause)
{
	LastDeathCause = Cause;

	// Delay antes de reaparecer (pantalla de muerte / fundido).
	GetWorldTimerManager().ClearTimer(RespawnTimer);
	GetWorldTimerManager().SetTimer(
		RespawnTimer, this, &AOlasCheckpointManager::RespawnPlayer, RespawnDelaySeconds, false);
}

void AOlasCheckpointManager::RespawnPlayer()
{
	AOlasPlayerCharacter* Player = GetPlayer();
	if (!Player)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Olas] RespawnPlayer sin jugador valido."));
		return;
	}

	// Elegir destino: ultimo checkpoint, o la posicion inicial como fallback.
	FTransform Target;
	if (ActiveCheckpoint)
	{
		Target = ActiveCheckpoint->GetRespawnTransform();
	}
	else if (bHasInitialTransform)
	{
		Target = InitialRespawnTransform;
	}
	else
	{
		Target = Player->GetActorTransform();
	}

	Player->SetActorTransform(Target, false, nullptr, ETeleportType::TeleportPhysics);

	// Orientar tambien el control (la camara FPS mira segun el controller).
	if (AController* C = Player->GetController())
	{
		FRotator R = Target.Rotator();
		R.Pitch = 0.f;
		R.Roll = 0.f;
		C->SetControlRotation(R);
	}

	Player->Revive();

	// Hook de "audio fantasma": el sistema de audio reproduce los lamentos de la
	// muerte anterior segun la causa. Mecanica narrativa del diseno.
	OnPlayerRespawned.Broadcast(LastDeathCause);

	UE_LOG(LogTemp, Log, TEXT("[Olas] Jugador respawneado (causa previa: %d)."), static_cast<int32>(LastDeathCause));
}

AOlasPlayerCharacter* AOlasCheckpointManager::GetPlayer() const
{
	return Cast<AOlasPlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}
