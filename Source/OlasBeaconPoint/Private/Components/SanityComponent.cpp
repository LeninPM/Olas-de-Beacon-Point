// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Components/SanityComponent.h"

USanityComponent::USanityComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USanityComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentSanity = MaxSanity;
	OnSanityChanged.Broadcast(CurrentSanity, MaxSanity);
}

void USanityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (ThreatSources > 0)
	{
		SetSanity(CurrentSanity - ThreatDrainPerSecond * DeltaTime);
	}
	else if (CurrentSanity < MaxSanity)
	{
		SetSanity(CurrentSanity + RegenPerSecond * DeltaTime);
	}
}

void USanityComponent::AddThreatSource()
{
	++ThreatSources;
}

void USanityComponent::RemoveThreatSource()
{
	ThreatSources = FMath::Max(0, ThreatSources - 1);
}

void USanityComponent::DrainSanity(float Amount)
{
	SetSanity(CurrentSanity - FMath::Abs(Amount));
}

void USanityComponent::RestoreSanity(float Amount)
{
	SetSanity(CurrentSanity + FMath::Abs(Amount));
}

void USanityComponent::ResetToFull()
{
	ThreatSources = 0;
	SetSanity(MaxSanity);
}

void USanityComponent::SetSanity(float NewValue)
{
	const float Clamped = FMath::Clamp(NewValue, 0.f, MaxSanity);
	if (!FMath::IsNearlyEqual(Clamped, CurrentSanity))
	{
		CurrentSanity = Clamped;
		OnSanityChanged.Broadcast(CurrentSanity, MaxSanity);
	}
}
