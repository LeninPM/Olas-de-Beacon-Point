// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Core/OlasTypes.h"
#include "OlasGameMode.generated.h"

class AOlasWaveManager;
class AOlasCheckpointManager;

/**
 * GameMode del juego. Es el "orquestador": fija el pawn del jugador, localiza (o
 * spawnea) el WaveManager y el CheckpointManager y CONECTA sus eventos entre si.
 *
 * Cableado que hace en BeginPlay:
 *   Player.OnPlayerDied      -> CheckpointManager.HandlePlayerDied
 *   WaveManager.OnWaveCompleted -> (checkpoint implicito al iniciar la sig. ola)
 *
 * Mantener el cableado aqui evita que cada sistema tenga que "buscar" a los otros.
 */
UCLASS()
class OLASBEACONPOINT_API AOlasGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOlasGameMode();

protected:
	virtual void BeginPlay() override;

	/** Clase de WaveManager a spawnear si no hay ninguno colocado en el nivel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	TSubclassOf<AOlasWaveManager> WaveManagerClass;

	/** Clase de CheckpointManager a spawnear si no hay ninguno en el nivel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	TSubclassOf<AOlasCheckpointManager> CheckpointManagerClass;

private:
	/** Devuelve el primero del nivel; si no hay y se dio una clase, lo spawnea. */
	template <typename T>
	T* FindOrSpawn(TSubclassOf<T> Class);

	UPROPERTY()
	TObjectPtr<AOlasWaveManager> WaveManager;

	UPROPERTY()
	TObjectPtr<AOlasCheckpointManager> CheckpointManager;
};
