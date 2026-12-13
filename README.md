# Olas de Beacon Point — Fase 1 (Foundation)

Survival horror de evasión en primera persona (universo Trevor Henderson).
**MVP: Olas 0-4.** Lenguaje: **Java 21** · Motor: **jMonkeyEngine 3.10** · Build: **Gradle**.

> **Por qué Java/jME:** se buscó un stack **ligero y escalable** sin depender de Unreal Engine
> (50 GB+). jMonkeyEngine es 3D, open-source y se corre desde cualquier IDE con solo un JDK.
> La versión anterior en **Unreal Engine 5 / C++** se conserva en [`legacy-ue5/`](legacy-ue5/).

> Documentos de diseño: ver [`docs/game-spec.md`](docs/game-spec.md),
> [`docs/creatures-mvp.md`](docs/creatures-mvp.md), [`docs/game-architecture.json`](docs/game-architecture.json),
> [`docs/narrative-extreme.md`](docs/narrative-extreme.md) · Arquitectura: [`docs/ARQUITECTURA.md`](docs/ARQUITECTURA.md).

---

## 🚀 Cómo correrlo (solo necesitas un JDK 21)

```bash
./gradlew run
```

Eso es todo. El **Gradle wrapper** descarga Gradle y las dependencias de jME la primera vez;
no hay que instalar Gradle ni jME aparte. Se abre una ventana y ya puedes jugar la Fase 1.

| Tarea | Comando |
|---|---|
| Jugar | `./gradlew run` |
| Solo compilar | `./gradlew build` |
| Limpiar | `./gradlew clean` |

**Requisito único:** JDK 21 (ya lo tienes: `C:\Program Files\Java\jdk-21`). En Windows PowerShell usa `.\gradlew.bat run`.

### Controles
| Tecla | Acción |
|---|---|
| **WASD** | Moverte |
| **Ratón** | Mirar |
| **Shift** | Correr (gasta stamina) |
| **Ctrl** | Esconderte (invisible para la Vista) |
| **C** | Contener la respiración (silencia el Oído) |
| **E** | Interactuar (stub) |

Arriba a la izquierda hay un **HUD de debug** (vida, stamina, cordura, sigilo, ola).
Acércate al **cubo rojo** (criatura de prueba): te detecta por Vista/Oído, baja tu cordura
y, al tocarte, **mueres → respawn en el checkpoint**.

---

## ✅ Qué incluye esta Fase 1

| Sistema | Clase Java | Estado |
|---|---|---|
| Jugador FPS (mover, correr, esconderse, contener respiración, muerte instantánea) | `player.Player` | ✔ |
| Stamina (drena al correr, se agota, regenera) | `player.StaminaComponent` | ✔ |
| Cordura (baja con amenazas, se recupera) | `player.SanityComponent` | ✔ |
| Base de criaturas (sentidos intercambiables, FSM, contacto letal) | `creatures.Creature` | ✔ |
| Sentidos como estrategias (Vista/Oído/Olfato) | `creatures.senses.*` | ✔ |
| Interfaces de dominio (percibible / mortal) | `domain.Perceivable`, `domain.Mortal` | ✔ |
| Criatura de prueba (hostil, visible) | `creatures.TestDummy` | ✔ |
| Progresión de olas data-driven | `wave.WaveManager` + `wave.WaveDefinition` | ✔ |
| Checkpoints + respawn + hook de "audio fantasma" | `world.CheckpointManager` | ✔ |
| Composition root (construye y cablea TODO) | `Main` | ✔ |

Aplica **SOLID** y patrones (**Strategy** para sentidos, **Observer** para eventos,
**Template Method** en los hooks de criatura, **State** para el FSM, **Composition Root**).
Detalle en [`docs/ARQUITECTURA.md`](docs/ARQUITECTURA.md).

```
src/main/java/com/olas/
├── Main.java            (composition root: arma la escena y el juego por código)
├── core/                DeathCause · CreatureState (enums)
├── domain/              Perceivable · Mortal (interfaces → DIP/ISP)
├── player/              Player · StaminaComponent · SanityComponent
├── creatures/           Creature (base) · TestDummy
│   └── senses/          Sense (Strategy) · Sight/Hearing/Smell
├── wave/                WaveManager · WaveDefinition
└── world/               Checkpoint · CheckpointManager
```

---

## 🎧 Nota sobre el audio (importante)
> El diseño menciona "grabaciones reales" de víctimas. Eso **no** se puede hacer: usar audio real
> de personas sufriendo es ilegal y cruza el límite ético que tú mismo pusiste. Se logra el **mismo**
> efecto con **actores de voz** + **foley** + librerías con licencia (Freesound CC0, etc.). El sistema
> dinámico (síntesis + DSP guiado por la cordura) es idéntico; solo cambia de dónde sale el sample.

En jME el audio dinámico se hace con `AudioNode` + filtros/efectos del motor, controlados por
`SanityComponent` (a menos cordura, más distorsión). Es trabajo de una fase posterior.

---

## 🗺️ Siguiente
- **Física + caminar con gravedad y colisión** (jME `BetterCharacterControl` + Bullet) → habilita muerte por caída.
- **Línea de visión real** (raycast) en `SightSense` cuando haya geometría que bloquee.
- Las 10 criaturas canónicas (subclases de `Creature`) y las olas 1-4.
- IA de persecución (pathfinding/NavMesh de jME) para las criaturas que cazan.
- Audio dinámico y post-proceso guiados por la cordura.

---

## 🧱 Versión Unreal Engine (archivada)
La implementación original en **UE5/C++** (con la misma arquitectura SOLID) está en
[`legacy-ue5/`](legacy-ue5/). Se dejó de lado por el peso de Unreal, no por el diseño:
los conceptos son los mismos y se portaron 1:1 a Java.

---
*Última actualización: 2026-12-13*
