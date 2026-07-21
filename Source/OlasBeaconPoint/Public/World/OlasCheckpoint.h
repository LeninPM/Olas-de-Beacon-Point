// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OlasCheckpoint.generated.h"

class UBoxComponent;
class UArrowComponent;

/**
 * Punto de control colocable en el nivel. Cuando el jugador entra en su volumen,
 * se lo notifica al AOlasCheckpointManager, que lo memoriza como el respawn actual.
 *
 * Coloca uno al inicio de cada ola / sala clave (auto_save_on_wave_clear del JSON).
 */
UCLASS()
class OLASBEACONPOINT_API AOlasCheckpoint : public AActor
{
	GENERATED_BODY()

public:
	AOlasCheckpoint();

	/** Transform exacto donde reaparece el jugador (flecha = posicion + orientacion). */
	UFUNCTION(BlueprintPure, Category = "Olas|Checkpoint")
	FTransform GetRespawnTransform() const;

	UFUNCTION(BlueprintPure, Category = "Olas|Checkpoint")
	FName GetCheckpointId() const { return CheckpointId; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UBoxComponent> TriggerVolume;

	/** Marca donde y hacia donde reaparece el jugador. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Componentes")
	TObjectPtr<UArrowComponent> RespawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Checkpoint")
	FName CheckpointId = NAME_None;

	/** Si true, solo se puede activar una vez (no re-activa al volver a pasar). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Olas|Checkpoint")
	bool bOneShot = true;

private:
	UFUNCTION()
	void HandleBeginOverlap(
		UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool bAlreadyActivated = false;
};
