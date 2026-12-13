// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Core/OlasTypes.h"
#include "WaveManager.generated.h"

class UOlasWaveDataAsset;
class AOlasCreature;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWaveStarted, int32, WaveId, EWaveDangerLevel, Danger);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWaveCompleted, int32, WaveId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAllWavesCompleted);

/**
 * Orquesta la progresion de olas (0 -> 4). Al iniciar cada ola, activa las
 * criaturas correspondientes; al completarla, avisa (el GameMode enlaza esto con
 * el checkpoint) y avanza.
 *
 * Se coloca UNO en el nivel (o lo spawnea el GameMode). Es data-driven: lee las
 * olas de un UOlasWaveDataAsset, asi que la progresion se ajusta sin tocar C++.
 *
 * Por que C++ y no Blueprint: la progresion es logica de estado critica y con
 * timers; en C++ es mas robusta y testeable. Los enganches visuales (intro de
 * ola, FX) se hacen en Blueprint escuchando los delegates de abajo.
 */
UCLASS()
class OLASBEACONPOINT_API AOlasWaveManager : public AActor
{
	GENERATED_BODY()

public:
	AOlasWaveManager();

	/** Empieza el juego en la primera ola del data asset. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Waves")
	void StartGame();

	/** Marca la ola actual como superada y avanza a la siguiente (o termina el juego). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Waves")
	void CompleteCurrentWave();

	/** Registra una criatura spawneada en runtime para que el manager la controle. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Waves")
	void RegisterCreature(AOlasCreature* Creature);

	/** Inyecta los datos de olas (permite construir las olas por codigo). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Waves")
	void SetWaveData(UOlasWaveDataAsset* InWaveData) { WaveData = InWaveData; }

	UFUNCTION(BlueprintPure, Category = "Olas|Waves")
	int32 GetCurrentWaveId() const;

	UFUNCTION(BlueprintPure, Category = "Olas|Waves")
	bool IsGameActive() const { return CurrentWaveIndex >= 0; }

	// ----- Eventos -----
	UPROPERTY(BlueprintAssignable, Category = "Olas|Waves")
	FOnWaveStarted OnWaveStarted;

	UPROPERTY(BlueprintAssignable, Category = "Olas|Waves")
	FOnWaveCompleted OnWaveCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Olas|Waves")
	FOnAllWavesCompleted OnAllWavesCompleted;

protected:
	virtual void BeginPlay() override;

	/** Datos de las olas (crea el asset en el editor y asignalo aqui). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Waves")
	TObjectPtr<UOlasWaveDataAsset> WaveData;

	/** Si true, llama StartGame() automaticamente en BeginPlay. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Waves")
	bool bAutoStart = true;

private:
	void StartWaveByIndex(int32 Index);
	void AdvanceWave();

	/** Activa las criaturas del nivel de esta ola y desactiva las demas. */
	void ActivateCreaturesForWave(int32 WaveId);

	/** Spawnea las CreaturesToSpawn de la definicion (si las hay). */
	void SpawnCreaturesForWave(const struct FOlasWaveDefinition& Def);

	UPROPERTY()
	TArray<TObjectPtr<AOlasCreature>> ManagedCreatures;

	int32 CurrentWaveIndex = -1;
	FTimerHandle AutoAdvanceTimer;
};
