// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Wave/WaveManager.h"
#include "Wave/WaveDataAsset.h"
#include "Creatures/OlasCreature.h"

#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOlasWaveManager::AOlasWaveManager()
{
	PrimaryActorTick.bCanEverTick = false; // Funciona por eventos/timers, no por tick.
}

void AOlasWaveManager::BeginPlay()
{
	Super::BeginPlay();

	// Recoger todas las criaturas ya colocadas en el nivel para gestionarlas.
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, AOlasCreature::StaticClass(), Found);
	for (AActor* Actor : Found)
	{
		if (AOlasCreature* Creature = Cast<AOlasCreature>(Actor))
		{
			Creature->SetActivated(false); // Todas empiezan dormidas.
			ManagedCreatures.AddUnique(Creature);
		}
	}

	if (bAutoStart)
	{
		StartGame();
	}
}

void AOlasWaveManager::StartGame()
{
	if (!WaveData || WaveData->Waves.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Olas] WaveManager sin WaveData: no hay olas que iniciar."));
		return;
	}
	StartWaveByIndex(0);
}

void AOlasWaveManager::RegisterCreature(AOlasCreature* Creature)
{
	if (Creature)
	{
		ManagedCreatures.AddUnique(Creature);
	}
}

int32 AOlasWaveManager::GetCurrentWaveId() const
{
	if (WaveData && WaveData->Waves.IsValidIndex(CurrentWaveIndex))
	{
		return WaveData->Waves[CurrentWaveIndex].WaveId;
	}
	return -1;
}

void AOlasWaveManager::StartWaveByIndex(int32 Index)
{
	if (!WaveData || !WaveData->Waves.IsValidIndex(Index))
	{
		return;
	}

	CurrentWaveIndex = Index;
	const FOlasWaveDefinition& Def = WaveData->Waves[Index];

	// Activar criaturas de esta ola (y spawnear las configuradas por data).
	ActivateCreaturesForWave(Def.WaveId);
	SpawnCreaturesForWave(Def);

	UE_LOG(LogTemp, Log, TEXT("[Olas] Inicia Wave %d (%s)."), Def.WaveId, *Def.DisplayName.ToString());
	OnWaveStarted.Broadcast(Def.WaveId, Def.DangerLevel);

	// Auto-avance por tiempo, si la ola lo define.
	GetWorldTimerManager().ClearTimer(AutoAdvanceTimer);
	if (Def.AutoAdvanceSeconds > 0.f)
	{
		GetWorldTimerManager().SetTimer(
			AutoAdvanceTimer, this, &AOlasWaveManager::CompleteCurrentWave, Def.AutoAdvanceSeconds, false);
	}
}

void AOlasWaveManager::CompleteCurrentWave()
{
	if (!WaveData || !WaveData->Waves.IsValidIndex(CurrentWaveIndex))
	{
		return;
	}

	GetWorldTimerManager().ClearTimer(AutoAdvanceTimer);

	const int32 CompletedWaveId = WaveData->Waves[CurrentWaveIndex].WaveId;
	UE_LOG(LogTemp, Log, TEXT("[Olas] Wave %d superada."), CompletedWaveId);
	OnWaveCompleted.Broadcast(CompletedWaveId);

	AdvanceWave();
}

void AOlasWaveManager::AdvanceWave()
{
	const int32 NextIndex = CurrentWaveIndex + 1;
	if (WaveData && WaveData->Waves.IsValidIndex(NextIndex))
	{
		StartWaveByIndex(NextIndex);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("[Olas] Todas las olas completadas. Secuencia de escape."));
		OnAllWavesCompleted.Broadcast();
	}
}

void AOlasWaveManager::ActivateCreaturesForWave(int32 WaveId)
{
	for (AOlasCreature* Creature : ManagedCreatures)
	{
		if (!Creature) continue;
		// Activa las de esta ola; desactiva el resto para no acumular amenazas.
		Creature->SetActivated(Creature->GetWaveId() == WaveId);
	}
}

void AOlasWaveManager::SpawnCreaturesForWave(const FOlasWaveDefinition& Def)
{
	if (Def.CreaturesToSpawn.Num() == 0)
	{
		return;
	}

	// Placeholder de spawn: aparecen en la posicion del manager. En Fase 3 se
	// reemplaza por puntos de spawn por zona (spawn_zones del JSON).
	for (const TSubclassOf<AOlasCreature>& CreatureClass : Def.CreaturesToSpawn)
	{
		if (!CreatureClass) continue;

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AOlasCreature* Spawned = GetWorld()->SpawnActor<AOlasCreature>(
			CreatureClass, GetActorTransform(), Params);
		if (Spawned)
		{
			ManagedCreatures.AddUnique(Spawned);
			Spawned->SetActivated(true);
		}
	}
}
