// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Core/OlasTypes.h"
#include "CheckpointManager.generated.h"

class AOlasCheckpoint;
class AOlasPlayerCharacter;

/**
 * Se dispara justo tras respawnear, con la causa de la muerte ANTERIOR.
 * El sistema de audio lo escucha para reproducir el "audio fantasma" (los
 * lamentos de tu iteracion anterior) — mecanica narrativa clave del diseno.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerRespawned, EDeathCause, PreviousDeathCause);

/**
 * Gestiona respawn y checkpoints. Escucha la muerte del jugador (via GameMode),
 * espera un breve delay, lo teletransporta al ultimo checkpoint y lo revive.
 *
 * Coloca UNO en el nivel (o lo spawnea el GameMode). Si no hay checkpoint tocado
 * todavia, respawnea en el PlayerStart / posicion inicial guardada.
 */
UCLASS()
class OLASBEACONPOINT_API AOlasCheckpointManager : public AActor
{
	GENERATED_BODY()

public:
	AOlasCheckpointManager();

	/** Lo llama un AOlasCheckpoint cuando el jugador lo cruza. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Checkpoint")
	void SetActiveCheckpoint(AOlasCheckpoint* Checkpoint);

	/** Enganche a AOlasPlayerCharacter::OnPlayerDied (lo conecta el GameMode). */
	UFUNCTION()
	void HandlePlayerDied(EDeathCause Cause);

	/** Fuerza un respawn inmediato (util para debug o eventos scriptados). */
	UFUNCTION(BlueprintCallable, Category = "Olas|Checkpoint")
	void RespawnPlayer();

	UPROPERTY(BlueprintAssignable, Category = "Olas|Checkpoint")
	FOnPlayerRespawned OnPlayerRespawned;

protected:
	virtual void BeginPlay() override;

	/** Segundos de "pantalla de muerte" antes de reaparecer. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Checkpoint", meta = (ClampMin = "0"))
	float RespawnDelaySeconds = 2.0f;

private:
	/** Ultimo checkpoint tocado. Si es null se usa InitialRespawnTransform. */
	UPROPERTY()
	TObjectPtr<AOlasCheckpoint> ActiveCheckpoint;

	/** Transform de respawn de fallback (posicion inicial del jugador). */
	FTransform InitialRespawnTransform;
	bool bHasInitialTransform = false;

	EDeathCause LastDeathCause = EDeathCause::Unknown;
	FTimerHandle RespawnTimer;

	AOlasPlayerCharacter* GetPlayer() const;
};
