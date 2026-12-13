// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Creatures/Senses/OlasSense.h"
#include "Interfaces/OlasInterfaces.h"
#include "Engine/World.h"

// ----------------------------------------------------------------- Vista -----

UOlasSightSense::UOlasSightSense()
{
	Range = 2000.f;
}

bool UOlasSightSense::CanDetect(const AActor* Observer, AActor* Target) const
{
	if (!Observer || !Target)
	{
		return false;
	}

	const IOlasPerceivable* P = Cast<IOlasPerceivable>(Target);
	if (!P || !P->IsPerceivable() || P->IsHiddenFromSight())
	{
		return false; // escondido = invisible para la vista
	}

	const FVector Eyes = Observer->GetActorLocation();
	const FVector TargetLoc = P->GetPerceptionLocation();
	const FVector ToTarget = TargetLoc - Eyes;

	if (ToTarget.Size() > Range)
	{
		return false;
	}

	// Dentro del cono de vision?
	const float CosHalf = FMath::Cos(FMath::DegreesToRadians(HalfAngleDegrees));
	if (FVector::DotProduct(Observer->GetActorForwardVector(), ToTarget.GetSafeNormal()) < CosHalf)
	{
		return false;
	}

	// Linea de vision despejada?
	if (bRequiresLineOfSight && Observer->GetWorld())
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(Observer);
		Params.AddIgnoredActor(Target);
		if (Observer->GetWorld()->LineTraceSingleByChannel(Hit, Eyes, TargetLoc, ECC_Visibility, Params))
		{
			return false; // algo bloquea la vista
		}
	}

	return true;
}

// ------------------------------------------------------------------ Oido -----

UOlasHearingSense::UOlasHearingSense()
{
	Range = 1500.f;
}

bool UOlasHearingSense::CanDetect(const AActor* Observer, AActor* Target) const
{
	if (!Observer || !Target)
	{
		return false;
	}

	const IOlasPerceivable* P = Cast<IOlasPerceivable>(Target);
	if (!P || !P->IsPerceivable() || !P->IsEmittingNoise())
	{
		return false; // sin ruido no hay nada que oir
	}

	return FVector::Dist(Observer->GetActorLocation(), P->GetPerceptionLocation()) <= Range;
}

// ---------------------------------------------------------------- Olfato -----

UOlasSmellSense::UOlasSmellSense()
{
	Range = 800.f;
}

bool UOlasSmellSense::CanDetect(const AActor* Observer, AActor* Target) const
{
	if (!Observer || !Target)
	{
		return false;
	}

	const IOlasPerceivable* P = Cast<IOlasPerceivable>(Target);
	if (!P || !P->IsPerceivable())
	{
		return false; // ignora sigilo y linea de vision a proposito
	}

	return FVector::Dist(Observer->GetActorLocation(), P->GetPerceptionLocation()) <= Range;
}
