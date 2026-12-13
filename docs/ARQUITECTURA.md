# Arquitectura — Olas de Beacon Point

Cómo está construido el código de la Fase 1: los **patrones de diseño** y los
**principios SOLID** que se aplican, y por qué. El objetivo doble es: (a) que el
juego se levante **a puro código** (sin crear mapa ni assets a mano), y (b) que la
base sea extensible para las 10 criaturas y las 5 olas del MVP sin reescribir el core.

---

## 1. Visión general

```
                    AOlasGameMode  (Composition Root)
                          │  InitGame(): construye y cablea TODO
      ┌───────────────┬───┴───────────┬──────────────────┐
      ▼               ▼               ▼                  ▼
 AOlasGreyboxArena  AOlasWaveManager  AOlasCheckpointMgr  AOlasPlayerCharacter
 (suelo/luz/cajas)  (olas data-driven) (respawn)          │ implementa:
                          │                               │  IOlasPerceivable
                          ▼                               │  IOlasMortal
                     AOlasCreature (abstract) ────────────┘
                          │  tiene  TArray<UOlasSense>  (Strategy)
                          ▼
                 UOlasSightSense / UOlasHearingSense / UOlasSmellSense
```

El jugador **no** conoce a las criaturas y las criaturas **no** conocen la clase
del jugador: ambos se comunican a través de **interfaces** (`IOlasPerceivable`,
`IOlasMortal`). Eso es inversión de dependencias (la D de SOLID).

---

## 2. Principios SOLID

### S — Responsabilidad única (SRP)
Cada clase hace una cosa:
- `UStaminaComponent` → solo stamina. `USanityComponent` → solo sanidad.
- `AOlasGreyboxArena` → solo construir el escenario de prueba.
- `AOlasWaveManager` → solo la progresión de olas. `AOlasCheckpointManager` → solo respawn.
- Cada `UOlasSense` → solo **una** forma de detectar.

### O — Abierto/Cerrado (OCP)
Añadir un **sentido nuevo** (p.ej. "detectar calor") = crear una subclase de
`UOlasSense`. No se toca `AOlasCreature` ni los sentidos existentes.
Añadir una **criatura** = subclase de `AOlasCreature` que compone sus sentidos y
sobrescribe hooks. El core queda cerrado a modificación, abierto a extensión.

### L — Sustitución de Liskov (LSP)
Cualquier `UOlasSense` es intercambiable en la lista `Senses`: la criatura llama
`CanDetect(...)` sin saber cuál es. Cualquier `AOlasCreature` concreta funciona
donde se espera la base. Cualquier actor `IOlasMortal` puede morir por contacto.

### I — Segregación de interfaces (ISP)
En vez de una interfaz gorda, dos pequeñas según el cliente:
- `IOlasPerceivable` → lo que un **sentido** necesita consultar (posición, ruido, sigilo).
- `IOlasMortal` → lo que el **contacto letal** necesita (matar, ¿vivo?).
Una criatura futura podría ser `IOlasPerceivable` sin ser `IOlasMortal`.

### D — Inversión de dependencias (DIP)
- Los sentidos dependen de `IOlasPerceivable`, no de `AOlasPlayerCharacter`.
- El contacto letal depende de `IOlasMortal`, no del jugador concreto.
- El `AOlasGameMode` (alto nivel) inyecta las dependencias (DataAsset de olas,
  clases de managers y de la criatura de prueba) en lugar de que cada sistema se
  busque a sí mismo.

---

## 3. Patrones de diseño

| Patrón | Dónde | Para qué |
|---|---|---|
| **Composition Root** | `AOlasGameMode::InitGame` | Un único sitio crea y conecta todo el grafo de objetos. |
| **Strategy** | `UOlasSense` + subclases | La detección es un objeto intercambiable, no un `if` dentro de la criatura. |
| **Observer** | `FOnPlayerDied`, `FOnWaveStarted`, `FOnStaminaChanged`… (multicast delegates) | Desacopla quién emite un evento de quién reacciona. |
| **Template Method** | `OnActivated()`, `OnPlayerCaught()` (`BlueprintNativeEvent`) | La base define el flujo; la subclase/Blueprint rellena los huecos (FX, audio). |
| **State (FSM)** | `ECreatureState` + `SetCreatureState` | Estado explícito de la criatura; la IA concreta decide transiciones. |
| **Composition over inheritance** | Stamina/Sanidad como `UActorComponent` | Reutilizables, testeables, sin herencia frágil. |
| **Data-Driven** | `UOlasWaveDataAsset` | Las olas son datos, no código (editables sin recompilar). |

---

## 4. Arranque "a puro código" (sin assets)

El reto: poder **dar Play en un nivel vacío** y jugar. Lo resuelve el
`AOlasGameMode` como *composition root*, en dos fases:

**`InitGame` (antes de que entre el jugador):**
1. Crea un `APlayerStart` si el mapa no trae uno (en `(0,0,160)`, sobre el suelo).
2. Si `bBuildGreybox`: spawnea `AOlasGreyboxArena` y llama `Build()` → suelo, cajas,
   escalones, una repisa alta (para probar caída letal), luz direccional y sky light.
   Usa mallas/materiales del engine (`/Engine/BasicShapes/Cube`), cargadas en runtime.
3. `FindOrSpawn` del `WaveManager` y el `CheckpointManager`.
4. `BuildCodeWaves()`: crea un `UOlasWaveDataAsset` **en memoria** (Wave 0) y se lo
   **inyecta** al WaveManager con `SetWaveData(...)`.
5. Si `bSpawnTestContent`: spawnea un `AOlasCheckpoint` inicial y una
   `ACreature_TestDummy` (hostil, Wave 0, con un cubo visible y sentidos Vista+Oído).

**`BeginPlay` (ya con jugador):**
6. Cablea el evento `Player.OnPlayerDied → CheckpointManager.HandlePlayerDied` (Observer).

Resultado: `Play` en nivel vacío → el jugador cae al suelo, ve el cubo hostil, lo
toca, muere y respawnea en el checkpoint. Todo sin tocar el editor.

> Para usar tu propio mapa canónico, un BP hijo del GameMode con `bBuildGreybox` y
> `bSpawnTestContent` en `false` desactiva el autoarmado.

---

## 5. Flujo de detección (ejemplo)

```
AOlasCreature::TickBuiltInDetection()
   └─ CanSensePlayer(Target)                 // Target = AActor* (DIP)
        └─ para cada UOlasSense en Senses:    // Strategy
             Sense->CanDetect(this, Target)
                └─ Cast<IOlasPerceivable>(Target)   // DIP: no conoce al jugador
                     ├─ Vista : cono + rango + línea de visión, bloqueada por sigilo
                     ├─ Oído  : rango, solo si IsEmittingNoise()
                     └─ Olfato: rango corto, ignora sigilo
   └─ si alguno detecta → State = Chasing (FSM)
```

El contacto letal es independiente de la detección:
```
AOlasCreature::HandleContactBeginOverlap(OtherActor)
   └─ Cast<IOlasMortal>(OtherActor)          // DIP
        └─ Mortal->KillInstantly(CreatureContact)
   └─ OnPlayerCaught(OtherActor)             // Template Method (FX/audio en subclase)
```

---

## 6. Qué falta (fases siguientes)

- **IA real** (Behavior Trees + `AIPerception`) → poner `bUseBuiltInDetection = false`
  en las criaturas que la usen. La detección por `UOlasSense` queda como fallback/base.
- Las 10 criaturas canónicas (subclases de `AOlasCreature`).
- Audio dinámico (MetaSounds + submix DSP guiado por sanidad). Ver nota ética en el README.
- Migrar input legacy → Enhanced Input en la fase de pulido.

---

_Última actualización: 2026-12-13_
