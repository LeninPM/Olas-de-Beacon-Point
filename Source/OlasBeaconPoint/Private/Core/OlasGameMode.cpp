// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Core/OlasGameMode.h"
#include "Player/OlasPlayerCharacter.h"
#include "Wave/WaveManager.h"
#include "Wave/WaveDataAsset.h"
#include "World/CheckpointManager.h"
#include "World/OlasCheckpoint.h"
#include "World/OlasGreyboxArena.h"
#include "Creatures/OlasCreature.h"
#include "Creatures/Creature_TestDummy.h"

#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

AOlasGameMode::AOlasGameMode()
{
	// El pawn por defecto es nuestro jugador en primera persona.
	DefaultPawnClass = AOlasPlayerCharacter::StaticClass();

	// Clases por defecto que el composition root construira si hace falta.
	WaveManagerClass = AOlasWaveManager::StaticClass();
	CheckpointManagerClass = AOlasCheckpointManager::StaticClass();
	TestCreatureClass = ACreature_TestDummy::StaticClass();
}

void AOlasGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// --- 1) PlayerStart (si el mapa vacio no trae uno) ---
	// Se crea ANTES del login del jugador (por eso InitGame), para que el pawn
	// aparezca sobre el suelo del greybox.
	if (!UGameplayStatics::GetActorOfClass(World, APlayerStart::StaticClass()))
	{
		World->SpawnActor<APlayerStart>(FVector(0.f, 0.f, 160.f), FRotator::ZeroRotator);
	}

	// --- 2) Greybox autoconstruido (suelo, cajas, luces) ---
	if (bBuildGreybox && !UGameplayStatics::GetActorOfClass(World, AOlasGreyboxArena::StaticClass()))
	{
		if (AOlasGreyboxArena* Arena = World->SpawnActor<AOlasGreyboxArena>())
		{
			Arena->Build();
		}
	}

	// --- 3) Managers + olas por codigo ---
	WaveManager = FindOrSpawn<AOlasWaveManager>(WaveManagerClass);
	CheckpointManager = FindOrSpawn<AOlasCheckpointManager>(CheckpointManagerClass);
	BuildCodeWaves();

	// --- 4) Contenido de prueba (criatura hostil + checkpoint inicial) ---
	if (bSpawnTestContent)
	{
		World->SpawnActor<AOlasCheckpoint>(FVector(0.f, 0.f, 120.f), FRotator::ZeroRotator);
		if (TestCreatureClass)
		{
			World->SpawnActor<AOlasCreature>(TestCreatureClass, FVector(700.f, 0.f, 150.f), FRotator(0.f, 180.f, 0.f));
		}
	}
}

void AOlasGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Por si InitGame no los dejo resueltos.
	if (!WaveManager)      { WaveManager = FindOrSpawn<AOlasWaveManager>(WaveManagerClass); }
	if (!CheckpointManager){ CheckpointManager = FindOrSpawn<AOlasCheckpointManager>(CheckpointManagerClass); }

	// --- Cableado de eventos (Observer): muerte -> respawn ---
	AOlasPlayerCharacter* Player =
		Cast<AOlasPlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));

	if (Player && CheckpointManager)
	{
		Player->OnPlayerDied.AddDynamic(CheckpointManager, &AOlasCheckpointManager::HandlePlayerDied);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[Olas] GameMode: falta Player o CheckpointManager al cablear eventos."));
	}
}

void AOlasGameMode::BuildCodeWaves()
{
	if (!WaveManager)
	{
		return;
	}

	// Construimos las olas por CODIGO (sin depender de un DataAsset en disco).
	UOlasWaveDataAsset* Data = NewObject<UOlasWaveDataAsset>(WaveManager);

	FOlasWaveDefinition Wave0;
	Wave0.WaveId = 0;
	Wave0.DisplayName = FText::FromString(TEXT("Wave 0 - Prueba"));
	Wave0.DangerLevel = EWaveDangerLevel::None;
	Wave0.IntroCaption = FText::FromString(TEXT("Algo se mueve en Beacon Point..."));
	Data->Waves.Add(Wave0);

	WaveManager->SetWaveData(Data);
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
