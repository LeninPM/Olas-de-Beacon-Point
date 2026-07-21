// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Core/OlasTypes.h"
#include "OlasPlayerCharacter.generated.h"

class UCameraComponent;
class UStaminaComponent;
class USanityComponent;
class UInputMappingContext;
class UInputAction;
class UAIPerceptionStimuliSourceComponent;
struct FInputActionValue;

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
 *  - Input: Enhanced Input (los assets se asignan en el editor).
 */
UCLASS()
class OLASBEACONPOINT_API AOlasPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AOlasPlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// ---------------------------------------------------------------- Vida ----

	/** Mata al jugador al instante. Idempotente: llamarlo dos veces no hace nada. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Vida")
	void KillInstantly(EDeathCause Cause);

	/** Revive al jugador (lo llama el CheckpointManager tras teletransportarlo). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Vida")
	void Revive();

	UFUNCTION(BlueprintPure, Category = "Olas|Vida")
	bool IsAlive() const { return bIsAlive; }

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

	// ------------------------------------------------- Enhanced Input ---------
	// Estos assets se crean en el editor y se asignan en el detalle del Blueprint
	// hijo (BP_OlasPlayer). Ver README -> "Paso 3: Input assets".

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Input")
	TObjectPtr<UInputAction> HoldBreathAction;

private:
	// ----- Handlers de input -----
	void Input_Move(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_SprintStart(const FInputActionValue& Value);
	void Input_SprintStop(const FInputActionValue& Value);
	void Input_CrouchToggle(const FInputActionValue& Value);
	void Input_Interact(const FInputActionValue& Value);
	void Input_HoldBreathStart(const FInputActionValue& Value);
	void Input_HoldBreathStop(const FInputActionValue& Value);

	// ----- Helpers -----
	void UpdateMovementSpeed();
	void UpdateBreath(float DeltaSeconds);
	void UpdateNoise(float DeltaSeconds);
	void ReportNoise(float Loudness);

	// ----- Estado runtime -----
	bool bIsAlive = true;
	bool bWantsToSprint = false;
	bool bIsHoldingBreath = false;
	bool bIsHidden = false;

	float BreathTimer = 0.f;       // Cuenta atras mientras se contiene la respiracion
	float NoiseAccumulator = 0.f;  // Para espaciar los reportes de ruido
	float HighestZWhileFalling = 0.f; // Para calcular la altura de caida
};
