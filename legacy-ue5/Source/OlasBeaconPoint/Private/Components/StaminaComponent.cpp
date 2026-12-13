// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Components/StaminaComponent.h"

UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentStamina = MaxStamina;
	BroadcastChanged();
}

void UStaminaComponent::SetSprinting(bool bNewSprinting)
{
	// Solo permitimos activar sprint si el componente lo autoriza (hay stamina, no agotado).
	if (bNewSprinting && !CanSprint())
	{
		bNewSprinting = false;
	}

	if (bSprinting != bNewSprinting)
	{
		bSprinting = bNewSprinting;
		if (!bSprinting)
		{
			TimeSinceStoppedSprinting = 0.f;
		}
	}
}

void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const float PrevStamina = CurrentStamina;

	if (bSprinting && CurrentStamina > 0.f)
	{
		// --- Drenaje ---
		CurrentStamina = FMath::Max(0.f, CurrentStamina - DrainPerSecond * DeltaTime);

		if (CurrentStamina <= 0.f)
		{
			// Agotamiento: se corta el sprint y se bloquea hasta recuperar el umbral.
			bExhausted = true;
			bSprinting = false;
			TimeSinceStoppedSprinting = 0.f;
			OnExhausted.Broadcast();
		}
	}
	else
	{
		// --- Regeneracion (tras un breve delay) ---
		TimeSinceStoppedSprinting += DeltaTime;
		if (TimeSinceStoppedSprinting >= RegenDelaySeconds && CurrentStamina < MaxStamina)
		{
			CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + RegenPerSecond * DeltaTime);

			// Salir del estado de agotamiento al superar el umbral de recuperacion.
			if (bExhausted && CurrentStamina >= ExhaustionRecoveryThreshold)
			{
				bExhausted = false;
				OnRecovered.Broadcast();
			}
		}
	}

	if (!FMath::IsNearlyEqual(PrevStamina, CurrentStamina))
	{
		BroadcastChanged();
	}
}

void UStaminaComponent::ResetToFull()
{
	CurrentStamina = MaxStamina;
	bExhausted = false;
	bSprinting = false;
	TimeSinceStoppedSprinting = 0.f;
	BroadcastChanged();
}

void UStaminaComponent::BroadcastChanged()
{
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
}
