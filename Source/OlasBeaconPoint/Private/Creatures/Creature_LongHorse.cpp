// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#include "Creatures/Creature_LongHorse.h"

ACreature_LongHorse::ACreature_LongHorse()
{
	// --- Config canonica de Long Horse ---
	CreatureId = TEXT("creature_0_1");
	WaveId = 0;
	ThreatLevel = 0;
	bIsHostile = false;              // Benevolente: el contacto NO mata.
	DetectionSenses = 0;             // No "caza": no detecta al jugador.
	bUseBuiltInDetection = false;    // No necesita deteccion; es un presagio visual.
}

void ACreature_LongHorse::OnActivated_Implementation()
{
	Super::OnActivated_Implementation();

	// Al activarse, dispara el aviso (presagio). Los FX reales (cielo, audio de
	// huesos) se conectan en el nivel escuchando OnWarningTriggered.
	TriggerWarning();
}

void ACreature_LongHorse::TriggerWarning()
{
	UE_LOG(LogTemp, Log, TEXT("[Olas] Long Horse aparece: algo se acerca."));
	OnWarningTriggered.Broadcast(GetCreatureState(), GetCreatureState());
}
