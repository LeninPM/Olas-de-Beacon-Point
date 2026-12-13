// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Core/OlasTypes.h"
#include "WaveDataAsset.generated.h"

class AOlasCreature;

/**
 * Definicion de UNA ola. Es data (no codigo): un disenador la edita en el editor
 * sin tocar C++. Esto hace que la progresion sea "data-driven".
 */
USTRUCT(BlueprintType)
struct FOlasWaveDefinition
{
	GENERATED_BODY()

	/** 0-4 en el MVP. Debe coincidir con el WaveId de las criaturas de esta ola. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola", meta = (ClampMin = "0", ClampMax = "11"))
	int32 WaveId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola")
	EWaveDangerLevel DangerLevel = EWaveDangerLevel::None;

	/** Texto de intro que puede mostrar el HUD al empezar la ola. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola", meta = (MultiLine = "true"))
	FText IntroCaption;

	/**
	 * Segundos hasta auto-avanzar a la siguiente ola.
	 * 0 = la ola NO avanza sola; espera un trigger externo (ej. el jugador llega
	 * a una zona, o completa un objetivo). El WaveManager expone CompleteCurrentWave().
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola", meta = (ClampMin = "0"))
	float AutoAdvanceSeconds = 0.f;

	/**
	 * Clases de criatura a spawnear al iniciar la ola (opcional).
	 * Si dejas esto vacio, el WaveManager en su lugar ACTIVA las criaturas ya
	 * colocadas a mano en el nivel cuyo WaveId coincida.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ola")
	TArray<TSubclassOf<AOlasCreature>> CreaturesToSpawn;
};

/**
 * Contiene la lista ordenada de olas del MVP (0-4). Crea un asset de este tipo
 * en el editor (Content/Data/DA_Waves) y asignalo al AOlasWaveManager.
 */
UCLASS(BlueprintType)
class OLASBEACONPOINT_API UOlasWaveDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas")
	TArray<FOlasWaveDefinition> Waves;
};
