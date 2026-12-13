// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SanityComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSanityChanged, float, Current, float, Max);

/**
 * Sanidad mental del jugador. Baja con la cercania/vision de criaturas y se
 * recupera en zonas seguras. El valor normalizado (0..1) alimenta efectos de
 * post-proceso (distorsion, saturacion) y el mix de audio (glitches, susurros).
 *
 * En Fase 1 gestiona solo el VALOR y sus eventos. Los efectos visuales/audio que
 * lo consumen se conectan en Fases 4-5 escuchando OnSanityChanged.
 */
UCLASS(ClassGroup = (Olas), meta = (BlueprintSpawnableComponent))
class OLASBEACONPOINT_API USanityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USanityComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/**
	 * Activa/desactiva el drenaje por proximidad a una amenaza. Se puede llamar
	 * varias veces (una por criatura cercana); usa un contador interno de fuentes.
	 */
	UFUNCTION(BlueprintCallable, Category = "Olas|Sanidad")
	void AddThreatSource();

	UFUNCTION(BlueprintCallable, Category = "Olas|Sanidad")
	void RemoveThreatSource();

	/** Golpe puntual de sanidad (ej. un susto scriptado, un cadaver, un jumpscare). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Sanidad")
	void DrainSanity(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Olas|Sanidad")
	void RestoreSanity(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Olas|Sanidad")
	void ResetToFull();

	UFUNCTION(BlueprintPure, Category = "Olas|Sanidad")
	float GetCurrent() const { return CurrentSanity; }

	/** 1.0 = cuerda, 0.0 = ruptura total. Conectar a post-proceso y audio DSP. */
	UFUNCTION(BlueprintPure, Category = "Olas|Sanidad")
	float GetNormalized() const { return MaxSanity > 0.f ? CurrentSanity / MaxSanity : 0.f; }

	UPROPERTY(BlueprintAssignable, Category = "Olas|Sanidad")
	FOnSanityChanged OnSanityChanged;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sanidad", meta = (ClampMin = "1"))
	float MaxSanity = 100.f;

	/** Sanidad/seg que se pierde mientras hay >=1 amenaza cerca. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sanidad", meta = (ClampMin = "0"))
	float ThreatDrainPerSecond = 5.f;

	/** Sanidad/seg que se recupera cuando no hay amenazas cerca. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sanidad", meta = (ClampMin = "0"))
	float RegenPerSecond = 2.f;

private:
	UPROPERTY(VisibleInstanceOnly, Category = "Olas|Sanidad")
	float CurrentSanity = 100.f;

	/** Nº de amenazas que actualmente drenan sanidad. Drena si > 0. */
	int32 ThreatSources = 0;

	void SetSanity(float NewValue);
};
