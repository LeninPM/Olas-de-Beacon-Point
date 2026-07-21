// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Core/OlasTypes.h"
#include "OlasCreature.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class AOlasPlayerCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCreatureStateChanged, ECreatureState, OldState, ECreatureState, NewState);

/**
 * Clase base de TODAS las criaturas (las 10 del MVP heredan de aqui).
 *
 * Por que APawn y no AActor (como decia el JSON): las criaturas que persiguen
 * necesitan poder ser poseidas por un AIController (Behavior Tree + Perception).
 * Las estaticas (Long Horse, Bridge Worm) simplemente no reciben controller.
 * APawn nos da ambas opciones sin duplicar codigo.
 *
 * Responsabilidades de la BASE (no de las criaturas concretas):
 *  - Identidad/config: id, nombre, ola, nivel de amenaza, sentidos de deteccion.
 *  - Contacto letal: overlap con el jugador -> muerte instantanea (si es hostil).
 *  - FSM minimo: estado + evento OnStateChanged (la IA concreta decide transiciones).
 *  - Activacion por ola: el WaveManager la "enciende" cuando llega su ola.
 *  - Deteccion basica opcional (bUseBuiltInDetection) como placeholder hasta
 *    conectar un Behavior Tree en Fase 3.
 */
UCLASS(Abstract)
class OLASBEACONPOINT_API AOlasCreature : public APawn
{
	GENERATED_BODY()

public:
	AOlasCreature();

	virtual void Tick(float DeltaSeconds) override;

	// ------------------------------------------------------- Activacion -------

	/** El WaveManager llama esto al iniciar la ola de esta criatura (o al terminarla). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Criatura")
	void SetActivated(bool bNewActivated);

	UFUNCTION(BlueprintPure, Category = "Olas|Criatura")
	bool IsActivated() const { return bActivated; }

	// ----------------------------------------------------------- Estado -------

	UFUNCTION(BlueprintCallable, Category = "Olas|Criatura")
	void SetCreatureState(ECreatureState NewState);

	UFUNCTION(BlueprintPure, Category = "Olas|Criatura")
	ECreatureState GetCreatureState() const { return CurrentState; }

	UPROPERTY(BlueprintAssignable, Category = "Olas|Criatura")
	FOnCreatureStateChanged OnStateChanged;

	// -------------------------------------------------------- Accesores -------

	UFUNCTION(BlueprintPure, Category = "Olas|Criatura")
	int32 GetWaveId() const { return WaveId; }

	UFUNCTION(BlueprintPure, Category = "Olas|Criatura")
	bool IsHostile() const { return bIsHostile; }

	UFUNCTION(BlueprintPure, Category = "Olas|Criatura")
	FName GetCreatureId() const { return CreatureId; }

protected:
	virtual void BeginPlay() override;

	// ----- Hooks para las subclases (patron Template Method) -----

	/** Se llama cuando la criatura pasa a estar activa. Sobrescribir para spawn FX, audio, IA. */
	UFUNCTION(BlueprintNativeEvent, Category = "Olas|Criatura")
	void OnActivated();
	virtual void OnActivated_Implementation() {}

	UFUNCTION(BlueprintNativeEvent, Category = "Olas|Criatura")
	void OnDeactivated();
	virtual void OnDeactivated_Implementation() {}

	/** Se llama al atrapar al jugador. La base ya ejecuta la muerte; extiende para FX/audio. */
	UFUNCTION(BlueprintNativeEvent, Category = "Olas|Criatura")
	void OnPlayerCaught(AOlasPlayerCharacter* Player);
	virtual void OnPlayerCaught_Implementation(AOlasPlayerCharacter* Player) {}

	/** Deteccion basica placeholder. Devuelve true si algun sentido activo percibe al jugador. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Criatura")
	bool CanSensePlayer(AOlasPlayerCharacter* Player) const;

	// ----- Componentes -----

	/** Root + hitbox de contacto letal. El overlap con el jugador dispara la muerte. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UCapsuleComponent> ContactHitbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<USkeletalMeshComponent> CreatureMesh;

	// ----- Config (rellena en cada subclase o en su Blueprint) -----

	/** Identificador estable (coincide con "id" del JSON, ej. "creature_0_1"). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config")
	FName CreatureId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config")
	FText DisplayName;

	/** Ola a la que pertenece (0-4). El WaveManager la usa para activarla. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config", meta = (ClampMin = "0", ClampMax = "4"))
	int32 WaveId = 0;

	/** Nivel de amenaza 0-10 (del JSON). 0 = benevolente. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config", meta = (ClampMin = "0", ClampMax = "10"))
	int32 ThreatLevel = 0;

	/** Si es hostil, el contacto mata al jugador. Long Horse / Big Charlie = false. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config")
	bool bIsHostile = true;

	/** Sentidos con los que detecta al jugador (bitmask). Ver EDetectionSense. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Config", meta = (Bitmask, BitmaskEnum = "/Script/OlasBeaconPoint.EDetectionSense"))
	uint8 DetectionSenses = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Deteccion", meta = (ClampMin = "0"))
	float SightRange = 2000.f;

	/** Medio angulo del cono de vision, en grados. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Deteccion", meta = (ClampMin = "0", ClampMax = "180"))
	float SightHalfAngleDegrees = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Deteccion", meta = (ClampMin = "0"))
	float HearingRange = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Deteccion", meta = (ClampMin = "0"))
	float SmellRange = 800.f;

	/**
	 * Si true, la base ejecuta una deteccion simple en Tick (Idle<->Chasing) como
	 * placeholder. Pon false en criaturas cuya IA maneje un Behavior Tree (Fase 3).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Deteccion")
	bool bUseBuiltInDetection = true;

private:
	UFUNCTION()
	void HandleContactBeginOverlap(
		UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void TickBuiltInDetection();

	bool bActivated = false;
	ECreatureState CurrentState = ECreatureState::Dormant;
};
