// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

// Se disparan hacia el HUD y hacia el PlayerCharacter (composicion, no herencia).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, Current, float, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaExhausted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaRecovered);

/**
 * Gestiona la stamina del jugador: se drena al esprintar y se regenera al parar.
 * Modela la "fatiga" que crea tension al huir. Valores por defecto tomados del
 * JSON de diseno (player_mechanics.movement).
 *
 * Diseno: es un UActorComponent para poder reutilizarlo (ej. un NPC que huye)
 * y para separar responsabilidades del PlayerCharacter.
 */
UCLASS(ClassGroup = (Olas), meta = (BlueprintSpawnableComponent))
class OLASBEACONPOINT_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStaminaComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Indica si el jugador esta intentando esprintar (lo llama el PlayerCharacter). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Stamina")
	void SetSprinting(bool bNewSprinting);

	/** True si queda stamina y no estamos en estado de agotamiento. */
	UFUNCTION(BlueprintPure, Category = "Olas|Stamina")
	bool CanSprint() const { return CurrentStamina > 0.f && !bExhausted; }

	UFUNCTION(BlueprintPure, Category = "Olas|Stamina")
	float GetCurrent() const { return CurrentStamina; }

	UFUNCTION(BlueprintPure, Category = "Olas|Stamina")
	float GetMax() const { return MaxStamina; }

	/** 0.0 = vacio, 1.0 = lleno. Ideal para barras del HUD. */
	UFUNCTION(BlueprintPure, Category = "Olas|Stamina")
	float GetNormalized() const { return MaxStamina > 0.f ? CurrentStamina / MaxStamina : 0.f; }

	UFUNCTION(BlueprintPure, Category = "Olas|Stamina")
	bool IsExhausted() const { return bExhausted; }

	/** Rellena la stamina al maximo (util al llegar a un checkpoint / zona segura). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Stamina")
	void ResetToFull();

	// ---- Eventos (para HUD, audio de respiracion, etc.) ----
	UPROPERTY(BlueprintAssignable, Category = "Olas|Stamina")
	FOnStaminaChanged OnStaminaChanged;

	/** Se dispara cuando la stamina llega a 0 (el jugador no puede esprintar hasta recuperarse). */
	UPROPERTY(BlueprintAssignable, Category = "Olas|Stamina")
	FOnStaminaExhausted OnExhausted;

	/** Se dispara cuando, tras agotarse, la stamina vuelve a un nivel usable. */
	UPROPERTY(BlueprintAssignable, Category = "Olas|Stamina")
	FOnStaminaRecovered OnRecovered;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Stamina", meta = (ClampMin = "1"))
	float MaxStamina = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Stamina", meta = (ClampMin = "0"))
	float DrainPerSecond = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Stamina", meta = (ClampMin = "0"))
	float RegenPerSecond = 10.f;

	/** Segundos de espera tras dejar de esprintar antes de empezar a regenerar. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Stamina", meta = (ClampMin = "0"))
	float RegenDelaySeconds = 1.0f;

	/**
	 * Al agotarse (stamina = 0) se entra en "exhausted". No se puede volver a
	 * esprintar hasta que la stamina supere este umbral. Evita el "tap-sprint".
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Stamina", meta = (ClampMin = "0"))
	float ExhaustionRecoveryThreshold = 25.f;

private:
	UPROPERTY(VisibleInstanceOnly, Category = "Olas|Stamina")
	float CurrentStamina = 100.f;

	bool bSprinting = false;
	bool bExhausted = false;
	float TimeSinceStoppedSprinting = 0.f;

	void BroadcastChanged();
};
