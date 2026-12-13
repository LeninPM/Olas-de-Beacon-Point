// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Creatures/Creature_TestDummy.h"
#include "Creatures/Senses/OlasSense.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ACreature_TestDummy::ACreature_TestDummy()
{
	// --- Config ---
	CreatureId = TEXT("test_dummy");
	WaveId = 0;              // Wave 0 => activa desde el inicio del juego (solo para probar).
	ThreatLevel = 2;
	bIsHostile = true;       // contacto = muerte del jugador
	bUseBuiltInDetection = true;

	// --- Visual de debug (cubo del engine) ---
	DebugMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DebugMesh"));
	DebugMesh->SetupAttachment(GetRootComponent()); // root = ContactHitbox (creado en la base)
	DebugMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 2.0f));
	DebugMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		DebugMesh->SetStaticMesh(CubeFinder.Object);
	}

	// --- Sentidos (patron Strategy, compuestos aqui) ---
	Senses.Add(CreateDefaultSubobject<UOlasSightSense>(TEXT("SightSense")));
	Senses.Add(CreateDefaultSubobject<UOlasHearingSense>(TEXT("HearingSense")));
}
