// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Core/OlasTypes.h"
#include "Interfaces/OlasInterfaces.h"
#include "OlasPlayerCharacter.generated.h"

class UCameraComponent;
class UStaminaComponent;
class USanityComponent;
class UAIPerceptionStimuliSourceComponent;

/** Se dispara al morir el jugador. El CheckpointManager lo escucha para respawnear. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerDied, EDeathCause, Cause);

/**
 * Personaje jugable en primera persona. SIN combate: solo caminar, correr,
 * agacharse, esconderse y contener la respiracion. El contacto con una criatura
 * hostil = muerte instantanea.
 *
 * Arquitectura:
 *  - Movimiento: CharacterMovementComponent (velocidad segun estado + stamina).
 *  - Stamina/Sanidad: UActorComponents (composicion).
 *  - Deteccion: UAIPerceptionStimuliSourceComponent -> las criaturas con
 *    AIPerception pueden "verlo/oirlo". Ademas emitimos ruido al correr.
 *  - Input: LEGACY (Axis/Action) mapeado en Config/DefaultInput.ini. Funciona
 *    apenas compila, sin crear assets. (Migrar a Enhanced Input en fase de pulido.)
 */
UCLASS()
class OLASBEACONPOINT_API AOlasPlayerCharacter : public ACharacter, public IOlasPerceivable, public IOlasMortal
{
	GENERATED_BODY()

public:
	AOlasPlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// ---------------------------------------------------------------- Vida ----
	// KillInstantly e IsAlive implementan la interfaz IOlasMortal (DIP).

	/** Mata al jugador al instante. Idempotente: llamarlo dos veces no hace nada. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Vida")
	virtual void KillInstantly(EDeathCause Cause) override;

	/** Revive al jugador (lo llama el CheckpointManager tras teletransportarlo). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Vida")
	void Revive();

	UFUNCTION(BlueprintPure, Category = "Olas|Vida")
	virtual bool IsAlive() const override { return bIsAlive; }

	// -------------------------------------------------- IOlasPerceivable ------
	// Lo que los Senses de las criaturas consultan (DIP: dependen de la interfaz).
	virtual FVector GetPerceptionLocation() const override { return GetActorLocation(); }
	virtual bool IsHiddenFromSight() const override { return bIsHidden; }
	virtual bool IsEmittingNoise() const override { return IsMakingNoise(); }
	virtual bool IsPerceivable() const override { return bIsAlive; }

	UPROPERTY(BlueprintAssignable, Category = "Olas|Vida")
	FOnPlayerDied OnPlayerDied;

	// ----------------------------------------------------------- Estado ------

	UFUNCTION(BlueprintPure, Category = "Olas|Movimiento")
	bool IsSprinting() const;

	UFUNCTION(BlueprintPure, Category = "Olas|Sigilo")
	bool IsHoldingBreath() const { return bIsHoldingBreath; }

	UFUNCTION(BlueprintCallable, Category = "Olas|Sigilo")
	void SetHidden(bool bNewHidden) { bIsHidden = bNewHidden; }

	UFUNCTION(BlueprintPure, Category = "Olas|Sigilo")
	bool IsHidden() const { return bIsHidden; }

	/**
	 * True si el jugador esta generando ruido audible por criaturas (corriendo y
	 * no agachado, no escondido, no conteniendo respiracion). Lo consultan las
	 * criaturas con deteccion por Oido.
	 */
	UFUNCTION(BlueprintPure, Category = "Olas|Sigilo")
	bool IsMakingNoise() const;

	// --------------------------------------------------------- Accesores ------

	UFUNCTION(BlueprintPure, Category = "Olas|Componentes")
	UStaminaComponent* GetStamina() const { return Stamina; }

	UFUNCTION(BlueprintPure, Category = "Olas|Componentes")
	USanityComponent* GetSanity() const { return Sanity; }

protected:
	virtual void BeginPlay() override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode) override;

	// ----------------------------------------------------- Componentes --------

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UStaminaComponent> Stamina;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<USanityComponent> Sanity;

	/** Registra al jugador como fuente de estimulos para la AIPerception de las criaturas. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UAIPerceptionStimuliSourceComponent> PerceptionSource;

	// ------------------------------------------------- Config movimiento ------
	// Valores del JSON de diseno (m/s) convertidos a cm/s (unidad de UE).

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Movimiento", meta = (ClampMin = "0"))
	float WalkSpeed = 450.f;    // 4.5 m/s

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Movimiento", meta = (ClampMin = "0"))
	float SprintSpeed = 800.f;  // 8.0 m/s

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Movimiento", meta = (ClampMin = "0"))
	float CrouchSpeed = 200.f;  // 2.0 m/s

	/** Altura de caida (cm) a partir de la cual el jugador muere. 10 m del JSON. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Movimiento", meta = (ClampMin = "0"))
	float FatalFallHeight = 1000.f;

	// ------------------------------------------------- Config respiracion -----

	/** Segundos maximos que se puede contener la respiracion antes del jadeo forzado. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sigilo", meta = (ClampMin = "1"))
	float MaxBreathHoldSeconds = 8.f;

	/** Sanidad perdida al fallar la respiracion (jadeo involuntario que delata al jugador). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sigilo", meta = (ClampMin = "0"))
	float GaspSanityPenalty = 5.f;

	// ------------------------------------------------- Deteccion por ruido ----

	/** Sonoridad del ruido emitido al correr (para AISense_Hearing de las criaturas). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sigilo", meta = (ClampMin = "0"))
	float RunNoiseLoudness = 1.5f;

	/** Cada cuantos segundos se reporta un evento de ruido mientras corres. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Sigilo", meta = (ClampMin = "0.05"))
	float NoiseReportInterval = 0.35f;

	// ------------------------------------------------- Debug ------------------
	/** Muestra stamina/sanidad/estado en pantalla durante el juego (solo pruebas). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Debug")
	bool bShowDebugReadout = true;

private:
	// ----- Handlers de input (LEGACY Axis/Action — sin assets, ver DefaultInput.ini) -----
	void Input_MoveForward(float Value);
	void Input_MoveRight(float Value);
	void Input_SprintStart();
	void Input_SprintStop();
	void Input_CrouchToggle();
	void Input_Interact();
	void Input_HoldBreathStart();
	void Input_HoldBreathStop();

	// ----- Helpers -----
	void UpdateMovementSpeed();
	void UpdateBreath(float DeltaSeconds);
	void UpdateNoise(float DeltaSeconds);
	void ReportNoise(float Loudness);
	void DrawDebugReadout();

	// ----- Estado runtime -----
	bool bIsAlive = true;
	bool bWantsToSprint = false;
	bool bIsHoldingBreath = false;
	bool bIsHidden = false;

	float BreathTimer = 0.f;       // Cuenta atras mientras se contiene la respiracion
	float NoiseAccumulator = 0.f;  // Para espaciar los reportes de ruido
	float HighestZWhileFalling = 0.f; // Para calcular la altura de caida
};
