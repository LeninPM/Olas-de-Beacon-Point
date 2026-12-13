// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Core/OlasTypes.h"
#include "OlasInterfaces.generated.h"

/**
 * Interfaces del dominio. Sirven para INVERTIR DEPENDENCIAS (SOLID - DIP):
 * las criaturas y los sentidos dependen de estas abstracciones, NO de la clase
 * concreta del jugador. Asi una criatura podria "percibir" o "matar" a cualquier
 * actor que implemente la interfaz (otro NPC, un senuelo, un test), sin cambiar.
 *
 * Tambien aplican ISP (Interface Segregation): se separan en dos interfaces
 * pequenas segun lo que cada cliente necesita:
 *   - IOlasPerceivable  -> lo que un SENTIDO necesita consultar.
 *   - IOlasMortal       -> lo que el CONTACTO letal necesita.
 */

// ---------------------------------------------------------------------------
//  IOlasPerceivable — un actor que las criaturas pueden percibir.
// ---------------------------------------------------------------------------
UINTERFACE(MinimalAPI)
class UOlasPerceivable : public UInterface
{
	GENERATED_BODY()
};

class IOlasPerceivable
{
	GENERATED_BODY()

public:
	/** Posicion a usar para distancia/linea de vision. */
	virtual FVector GetPerceptionLocation() const = 0;

	/** True si esta escondido (invisible para la Vista; el Olfato lo ignora). */
	virtual bool IsHiddenFromSight() const = 0;

	/** True si esta generando ruido audible (para el Oido). */
	virtual bool IsEmittingNoise() const = 0;

	/** True si sigue "presente" y percibible (vivo). */
	virtual bool IsPerceivable() const = 0;
};

// ---------------------------------------------------------------------------
//  IOlasMortal — un actor al que el contacto con una criatura puede matar.
// ---------------------------------------------------------------------------
UINTERFACE(MinimalAPI)
class UOlasMortal : public UInterface
{
	GENERATED_BODY()
};

class IOlasMortal
{
	GENERATED_BODY()

public:
	/** Mata al instante con la causa dada (idempotente en el implementador). */
	virtual void KillInstantly(EDeathCause Cause) = 0;

	virtual bool IsAlive() const = 0;
};
