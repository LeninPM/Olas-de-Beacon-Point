// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "Creatures/OlasCreature.h"
#include "Creature_LongHorse.generated.h"

/**
 * LONG HORSE (creature_0_1) — EJEMPLO de subclase que demuestra el patron.
 *
 * Wave 0, benevolente (NO hostil, no mata). Funciona como "sistema de aviso":
 * aparece antes de eventos peligrosos. Aqui sobrescribimos OnActivated para
 * disparar el aviso y exponemos un evento que el nivel/HUD puede escuchar.
 *
 * Usalo como plantilla para el resto de criaturas: configura los valores en el
 * constructor y sobrescribe solo los hooks que necesites.
 */
UCLASS()
class OLASBEACONPOINT_API ACreature_LongHorse : public AOlasCreature
{
	GENERATED_BODY()

public:
	ACreature_LongHorse();

	/** Fuerza una aparicion de aviso (lo puede llamar el WaveManager antes de una ola dura). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Long Horse")
	void TriggerWarning();

	/** El nivel/HUD puede escuchar esto para efectos de "presagio" (cambio de cielo, audio). */
	UPROPERTY(BlueprintAssignable, Category = "Olas|Long Horse")
	FOnCreatureStateChanged OnWarningTriggered;

protected:
	virtual void OnActivated_Implementation() override;
};
