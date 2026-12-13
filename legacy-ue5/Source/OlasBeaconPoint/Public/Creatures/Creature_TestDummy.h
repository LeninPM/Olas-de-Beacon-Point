// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "Creatures/OlasCreature.h"
#include "Creature_TestDummy.generated.h"

/**
 * Criatura de PRUEBA (no canon). Sirve para validar por codigo el contacto letal,
 * la deteccion por sentidos y el respawn, sin necesidad de assets: trae un cubo
 * del engine como visual y se configura hostil con Vista + Oido.
 *
 * Es tambien un ejemplo del patron: subclase concreta que SOLO ajusta config y
 * compone sus sentidos en el constructor; no reimplementa logica de deteccion.
 */
UCLASS()
class OLASBEACONPOINT_API ACreature_TestDummy : public AOlasCreature
{
	GENERATED_BODY()

public:
	ACreature_TestDummy();

protected:
	/** Visual de debug (cubo del engine) para verla sin modelo propio. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Olas|Debug")
	TObjectPtr<class UStaticMeshComponent> DebugMesh;
};
