// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "OlasSense.generated.h"

/**
 * PATRON STRATEGY — un "sentido" de deteccion intercambiable.
 *
 * Antes la deteccion vivia en if-chains dentro de la criatura (violaba OCP/SRP:
 * anadir un sentido = editar la criatura). Ahora cada sentido es su propia clase
 * y la criatura solo compone una lista de sentidos. Anadir uno nuevo (p.ej.
 * "detectar calor") = crear una subclase, SIN tocar AOlasCreature ni las demas.
 *
 * Es un UObject Instanced/EditInlineNew: se puede configurar por criatura tanto
 * desde C++ (CreateDefaultSubobject) como inline en el editor.
 */
UCLASS(Abstract, EditInlineNew, DefaultToInstanced, BlueprintType)
class OLASBEACONPOINT_API UOlasSense : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Devuelve true si este sentido percibe a Target desde Observer.
	 * Target se consulta via la interfaz IOlasPerceivable (DIP): el sentido no
	 * conoce la clase concreta del jugador.
	 */
	virtual bool CanDetect(const AActor* Observer, AActor* Target) const { return false; }

protected:
	/** Alcance maximo del sentido, en cm. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sentido", meta = (ClampMin = "0"))
	float Range = 1500.f;
};

/** VISTA: cono frontal + alcance + linea de vision. Lo bloquea el sigilo (IsHiddenFromSight). */
UCLASS(meta = (DisplayName = "Sentido - Vista"))
class OLASBEACONPOINT_API UOlasSightSense : public UOlasSense
{
	GENERATED_BODY()

public:
	UOlasSightSense();
	virtual bool CanDetect(const AActor* Observer, AActor* Target) const override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sentido", meta = (ClampMin = "0", ClampMax = "180"))
	float HalfAngleDegrees = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sentido")
	bool bRequiresLineOfSight = true;
};

/** OIDO: alcance esferico, solo detecta si el objetivo esta generando ruido. */
UCLASS(meta = (DisplayName = "Sentido - Oido"))
class OLASBEACONPOINT_API UOlasHearingSense : public UOlasSense
{
	GENERATED_BODY()

public:
	UOlasHearingSense();
	virtual bool CanDetect(const AActor* Observer, AActor* Target) const override;
};

/** OLFATO: alcance esferico corto. Atraviesa paredes e IGNORA el sigilo (The Fugitive). */
UCLASS(meta = (DisplayName = "Sentido - Olfato"))
class OLASBEACONPOINT_API UOlasSmellSense : public UOlasSense
{
	GENERATED_BODY()

public:
	UOlasSmellSense();
	virtual bool CanDetect(const AActor* Observer, AActor* Target) const override;
};
