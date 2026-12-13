// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "World/OlasGreyboxArena.h"

#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"

AOlasGreyboxArena::AOlasGreyboxArena()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AOlasGreyboxArena::Build()
{
	if (bBuilt)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Mallas/materiales del engine (siempre presentes). LoadObject en runtime.
	CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	BoxMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	// --- Suelo (cubo aplanado) ---
	SpawnBox(FVector(0.f, 0.f, -50.f), FVector(FloorSizeMeters, FloorSizeMeters, 1.f), TEXT("Floor"));

	// --- Algunas cajas de referencia / para saltar ---
	SpawnBox(FVector(500.f, 0.f, 50.f),    FVector(2.f, 2.f, 2.f), TEXT("Box_A"));
	SpawnBox(FVector(-500.f, 350.f, 100.f), FVector(2.f, 2.f, 4.f), TEXT("Box_B"));
	SpawnBox(FVector(300.f, -600.f, 25.f),  FVector(6.f, 1.f, 1.f), TEXT("Wall"));

	// --- Plataforma elevada para probar la muerte por caida (>10 m) ---
	// Escalones para subir caminando (cada peldano ~2 m de alto).
	for (int32 i = 0; i < 6; ++i)
	{
		const float Z = 100.f + i * 200.f;
		SpawnBox(FVector(-1000.f + i * 150.f, -900.f, Z - 100.f), FVector(1.5f, 3.f, (Z) / 100.f), TEXT("Step"));
	}
	// Repisa alta al final de los escalones (desde aqui, saltar = muerte por caida).
	SpawnBox(FVector(-100.f, -900.f, 1100.f), FVector(3.f, 3.f, 0.5f), TEXT("Ledge"));

	// --- Iluminacion (sin esto, nivel vacio = negro total) ---
	ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-50.f, -35.f, 0.f));
	if (Sun)
	{
		Sun->SetMobility(EComponentMobility::Movable);
		if (Sun->GetLightComponent())
		{
			Sun->GetLightComponent()->SetIntensity(8.f);
		}
	}

	ASkyLight* Sky = World->SpawnActor<ASkyLight>();
	if (Sky && Sky->GetLightComponent())
	{
		Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		Sky->GetLightComponent()->SetIntensity(1.0f);
		Sky->GetLightComponent()->RecaptureSky();
	}

	bBuilt = true;
	UE_LOG(LogTemp, Log, TEXT("[Olas] Greybox construido por codigo (suelo %dm)."), FMath::RoundToInt(FloorSizeMeters));
}

AStaticMeshActor* AOlasGreyboxArena::SpawnBox(const FVector& Location, const FVector& ScaleMeters, const FString& Name)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	AStaticMeshActor* Box = World->SpawnActor<AStaticMeshActor>(Location, FRotator::ZeroRotator);
	if (!Box)
	{
		return nullptr;
	}

	// Movable: es geometria creada en runtime (sin lightmaps horneados).
	Box->SetMobility(EComponentMobility::Movable);

	if (UStaticMeshComponent* Mesh = Box->GetStaticMeshComponent())
	{
		if (CubeMesh)     { Mesh->SetStaticMesh(CubeMesh); }
		if (BoxMaterial)  { Mesh->SetMaterial(0, BoxMaterial); }
		Mesh->SetWorldScale3D(ScaleMeters); // 1 cubo del engine = 1 m
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	}

#if WITH_EDITOR
	Box->SetActorLabel(FString::Printf(TEXT("Greybox_%s"), *Name));
#endif

	return Box;
}
