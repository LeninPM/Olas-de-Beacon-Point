// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Core/OlasGameMode.h"
#include "Player/OlasPlayerCharacter.h"
#include "Wave/WaveManager.h"
#include "World/CheckpointManager.h"

#include "Kismet/GameplayStatics.h"

AOlasGameMode::AOlasGameMode()
{
	// El pawn por defecto es nuestro jugador en primera persona.
	DefaultPawnClass = AOlasPlayerCharacter::StaticClass();

	// Por defecto, spawneamos las clases base si no hay instancias en el nivel.
	WaveManagerClass = AOlasWaveManager::StaticClass();
	CheckpointManagerClass = AOlasCheckpointManager::StaticClass();
}

void AOlasGameMode::BeginPlay()
{
	Super::BeginPlay();

	WaveManager = FindOrSpawn<AOlasWaveManager>(WaveManagerClass);
	CheckpointManager = FindOrSpawn<AOlasCheckpointManager>(CheckpointManagerClass);

	// --- Cableado de eventos ---
	AOlasPlayerCharacter* Player =
		Cast<AOlasPlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));

	if (Player && CheckpointManager)
	{
		// Muerte del jugador -> el CheckpointManager gestiona el respawn.
		Player->OnPlayerDied.AddDynamic(CheckpointManager, &AOlasCheckpointManager::HandlePlayerDied);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[Olas] GameMode: falta Player o CheckpointManager al cablear eventos."));
	}
}

template <typename T>
T* AOlasGameMode::FindOrSpawn(TSubclassOf<T> Class)
{
	// Prioridad: usar una instancia ya colocada en el nivel.
	if (AActor* Existing = UGameplayStatics::GetActorOfClass(this, T::StaticClass()))
	{
		return Cast<T>(Existing);
	}

	// Fallback: spawnear una si nos dieron la clase.
	if (Class)
	{
		return GetWorld()->SpawnActor<T>(Class, FTransform::Identity);
	}

	return nullptr;
}
