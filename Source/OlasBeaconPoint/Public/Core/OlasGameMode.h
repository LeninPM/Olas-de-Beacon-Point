// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Core/OlasTypes.h"
#include "OlasGameMode.generated.h"

class AOlasWaveManager;
class AOlasCheckpointManager;
class AOlasCreature;

/**
 * GameMode del juego = COMPOSITION ROOT (patron: raiz de composicion / inyeccion
 * de dependencias). Un unico sitio construye y CONECTA todo el sistema, de modo
 * que ningun otro objeto tiene que "buscar" a los demas (bajo acoplamiento, DIP).
 *
 * Para que el juego corra "a puro codigo" (nivel VACIO), en InitGame:
 *   1. Crea un PlayerStart si el mapa no trae uno.
 *   2. Autoconstruye el greybox (AOlasGreyboxArena) para tener suelo/luz.
 *   3. Crea WaveManager + CheckpointManager y las olas por codigo.
 *   4. (Opcional) spawnea contenido de prueba: una criatura hostil + checkpoint.
 * En BeginPlay cablea los eventos:
 *   Player.OnPlayerDied -> CheckpointManager.HandlePlayerDied
 */
UCLASS()
class OLASBEACONPOINT_API AOlasGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOlasGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

protected:
	virtual void BeginPlay() override;

	// ----- Opciones del arranque por codigo -----

	/** Autoconstruir el greybox (suelo/cajas/luces) para jugar en un nivel vacio. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	bool bBuildGreybox = true;

	/** Spawnear contenido de prueba (una criatura hostil + un checkpoint). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	bool bSpawnTestContent = true;

	/** Clase de WaveManager a spawnear si no hay ninguno colocado en el nivel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	TSubclassOf<AOlasWaveManager> WaveManagerClass;

	/** Clase de CheckpointManager a spawnear si no hay ninguno en el nivel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	TSubclassOf<AOlasCheckpointManager> CheckpointManagerClass;

	/** Criatura de prueba a spawnear cuando bSpawnTestContent = true. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Olas|Setup")
	TSubclassOf<AOlasCreature> TestCreatureClass;

private:
	/** Devuelve el primero del nivel; si no hay y se dio una clase, lo spawnea. */
	template <typename T>
	T* FindOrSpawn(TSubclassOf<T> Class);

	/** Crea unas olas minimas por codigo (sin necesitar un DataAsset en disco). */
	void BuildCodeWaves();

	UPROPERTY()
	TObjectPtr<AOlasWaveManager> WaveManager;

	UPROPERTY()
	TObjectPtr<AOlasCheckpointManager> CheckpointManager;
};
