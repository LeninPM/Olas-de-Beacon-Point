// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "OlasTypes.generated.h"

/**
 * Tipos compartidos por todo el juego (enums de estado, sentidos de deteccion, etc.).
 * Este header NO define clases: solo vocabulario comun para evitar dependencias cruzadas.
 */

/** Nivel de peligro de una ola. Mapea 1:1 con los "danger_level" del JSON de diseno. */
UENUM(BlueprintType)
enum class EWaveDangerLevel : uint8
{
	None        UMETA(DisplayName = "Wave 0 - Inofensiva"),
	Low         UMETA(DisplayName = "Wave 1 - Debil/Agresiva"),
	High        UMETA(DisplayName = "Wave 2 - Peligrosa"),
	Critical    UMETA(DisplayName = "Wave 3 - Extrema"),
	Apocalyptic UMETA(DisplayName = "Wave 4 - Apocaliptica")
};

/**
 * Estado del FSM (maquina de estados) de una criatura.
 * La IA concreta (Behavior Tree o custom en C++) decide las transiciones;
 * la clase base solo expone el estado para animacion/audio/gameplay.
 */
UENUM(BlueprintType)
enum class ECreatureState : uint8
{
	Dormant     UMETA(DisplayName = "Dormant"),    // Aun no activada por su ola
	Idle        UMETA(DisplayName = "Idle"),        // Activa pero sin detectar al jugador
	Patrolling  UMETA(DisplayName = "Patrolling"),
	Suspicious  UMETA(DisplayName = "Suspicious"),  // Detecto algo, investigando
	Alerted     UMETA(DisplayName = "Alerted"),
	Chasing     UMETA(DisplayName = "Chasing"),     // Persecucion activa
	Searching   UMETA(DisplayName = "Searching"),   // Perdio al jugador, buscando
	Returning   UMETA(DisplayName = "Returning")    // Volviendo a su zona/spawn
};

/**
 * Sentidos con los que una criatura puede detectar al jugador. Es un BITMASK:
 * una criatura puede combinar varios (ej. The Fugitive = Hearing | Smell).
 */
UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EDetectionSense : uint8
{
	None    = 0        UMETA(Hidden),
	Sight   = 1 << 0   UMETA(DisplayName = "Vista"),
	Hearing = 1 << 1   UMETA(DisplayName = "Oido"),
	Smell   = 1 << 2   UMETA(DisplayName = "Olfato")
};
ENUM_CLASS_FLAGS(EDetectionSense);

/** Causa de la muerte del jugador. Permite al sistema de respawn elegir el audio fantasma correcto. */
UENUM(BlueprintType)
enum class EDeathCause : uint8
{
	Unknown         UMETA(DisplayName = "Unknown"),
	CreatureContact UMETA(DisplayName = "Contacto con criatura"),
	Fall            UMETA(DisplayName = "Caida"),
	Environmental   UMETA(DisplayName = "Entorno")
};
