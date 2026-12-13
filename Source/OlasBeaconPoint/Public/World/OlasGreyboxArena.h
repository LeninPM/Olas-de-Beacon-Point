// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OlasGreyboxArena.generated.h"

/**
 * Construye por CODIGO un escenario de prueba (suelo, cajas, luces) usando mallas
 * del engine (/Engine/BasicShapes). Permite jugar la Fase 1 en un nivel VACIO:
 * no hay que modelar ni colocar nada a mano.
 *
 * Patron: un "Builder" sencillo — `Build()` ensambla el mundo a partir de la
 * config (SRP: su unica responsabilidad es levantar el greybox). El GameMode
 * (composition root) decide cuando llamarlo.
 */
UCLASS()
class OLASBEACONPOINT_API AOlasGreyboxArena : public AActor
{
	GENERATED_BODY()

public:
	AOlasGreyboxArena();

	/** Genera suelo, cajas y luces. Idempotente: no vuelve a construir si ya lo hizo. */
	UFUNCTION(BlueprintCallable, Category = "Olas|Greybox")
	void Build();

protected:
	/** Lado del suelo en metros (1 cubo del engine = 1 m). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Olas|Greybox", meta = (ClampMin = "5"))
	float FloorSizeMeters = 50.f;

private:
	/** Helper: spawnea un cubo del engine en Loc con escala en metros. */
	class AStaticMeshActor* SpawnBox(const FVector& Location, const FVector& ScaleMeters, const FString& Name);

	UPROPERTY()
	TObjectPtr<class UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<class UMaterialInterface> BoxMaterial;

	bool bBuilt = false;
};
