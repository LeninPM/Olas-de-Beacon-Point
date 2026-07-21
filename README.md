# Olas de Beacon Point — Fase 1 (Foundation)

Survival horror de evasión en primera persona (universo Trevor Henderson).
**MVP: Olas 0-4.** Motor: **Unreal Engine 5.4** · Backend: **C++** · Objetivo: 1080p @ 60 FPS.

> Documentos de diseño: ver [`docs/game-spec.md`](docs/game-spec.md),
> [`docs/creatures-mvp.md`](docs/creatures-mvp.md), [`docs/game-architecture.json`](docs/game-architecture.json),
> [`docs/narrative-extreme.md`](docs/narrative-extreme.md).

---

## ✅ Qué incluye esta Fase 1

Foundation jugable y limpia sobre la que se construyen las olas:

| Sistema | Clase C++ | Estado |
|---|---|---|
| Jugador FPS (mov., sprint, crouch, esconderse, contener respiración, muerte instantánea, fall damage) | `AOlasPlayerCharacter` | ✔ |
| Stamina (drena al correr, se agota, se regenera) | `UStaminaComponent` | ✔ |
| Sanidad mental (baja con amenazas, alimenta post-proceso/audio) | `USanityComponent` | ✔ |
| Base de criaturas (detección vista/oído/olfato, threat level, FSM, contacto letal) | `AOlasCreature` (abstract) | ✔ |
| Ejemplo de criatura heredada (Wave 0, benevolente) | `ACreature_LongHorse` | ✔ |
| Progresión de olas data-driven | `AOlasWaveManager` + `UOlasWaveDataAsset` | ✔ |
| Checkpoints + respawn + hook de "audio fantasma" | `AOlasCheckpointManager` + `AOlasCheckpoint` | ✔ |
| Orquestador (cablea todo) | `AOlasGameMode` | ✔ |

Arquitectura: **C++ para la lógica core**, **Blueprint para el contenido/FX** (los BP heredan de estas clases). Cada criatura hereda de `AOlasCreature` → modular. Detección basada en `AIPerception` (el jugador es *stimuli source*).

```
Source/OlasBeaconPoint/
├── Public/  Private/
│   ├── Core/        OlasTypes.h · OlasGameMode
│   ├── Player/      OlasPlayerCharacter
│   ├── Components/  StaminaComponent · SanityComponent
│   ├── Creatures/   OlasCreature (base) · Creature_LongHorse (ejemplo)
│   ├── Wave/        WaveManager · WaveDataAsset
│   └── World/       OlasCheckpoint · CheckpointManager
```

---

## 🚀 Puesta en marcha

### Paso 1 — Generar y compilar
1. Necesitas **Visual Studio 2022** (workload "Game development with C++") + **UE 5.4**.
2. Clic derecho en `OlasBeaconPoint.uproject` → **Generate Visual Studio project files**.
3. Abre `OlasBeaconPoint.sln` → **Build** (Development Editor, Win64). O abre el `.uproject` directamente y acepta compilar.

### Paso 2 — GameMode y mapa
- El GameMode global ya está fijado por `Config/DefaultEngine.ini` → `AOlasGameMode`.
- Crea un nivel de prueba (`Content/Maps/L_BeaconPoint_Greybox`) con un `PlayerStart` y algo de suelo/cajas.

### Paso 3 — Input assets (Enhanced Input)
El código usa Enhanced Input; los assets **se crean en el editor** (no como texto):
1. Crea un **Input Mapping Context** `IMC_Default`.
2. Crea **Input Actions**: `IA_Move` (Axis2D), `IA_Look` (Axis2D), `IA_Jump` (Digital), `IA_Sprint` (Digital), `IA_Crouch` (Digital), `IA_Interact` (Digital), `IA_HoldBreath` (Digital).
3. Mapea en `IMC_Default`: WASD→Move, Mouse XY→Look, Space→Jump, Shift→Sprint, Ctrl→Crouch, E→Interact, C→HoldBreath.
4. Crea `BP_OlasPlayer` (hereda de `AOlasPlayerCharacter`) y asigna los assets en la categoría **Olas|Input**. Pon `BP_OlasPlayer` como Default Pawn (o déjalo en el GameMode BP).

### Paso 4 — Olas y criaturas
1. Crea `DA_Waves` (Data Asset de tipo `OlasWaveDataAsset`) y define 5 entradas (WaveId 0..4).
2. Crea `BP_LongHorse` (hereda de `ACreature_LongHorse`), colócalo en el nivel.
3. Coloca un `AOlasWaveManager` en el nivel y asígnale `DA_Waves` (o deja que el GameMode lo spawnee).
4. Coloca `AOlasCheckpointManager` + varios `AOlasCheckpoint` (uno por ola).

### Paso 5 — Probar
Play In Editor. Deberías: caminar/correr (la stamina baja), agacharte, contener la respiración, y morir al tocar una criatura hostil activada → respawn en el checkpoint.

---

## ❓ Respuestas a tus 4 preguntas

### 1. ¿Qué placeholder assets necesito para testear?
Nada de arte propio todavía. Para probar Fase 1:
- **Jugador**: la cápsula + cámara ya bastan (FPS). Opcional: el Mannequin de UE.
- **Criaturas**: usa **primitivas** (cubo/cilindro escalado) como `CreatureMesh`, o `SKM_Manny` con material rojo. La hitbox de contacto ya funciona sin malla.
- **Nivel**: geometría del **Modeling Mode** o BSP/cubos (greybox). Un plano + cajas + un "puente" para probar caídas letales.
- **Checkpoints**: los `AOlasCheckpoint` se ven con su `ArrowComponent`; no necesitan arte.
- **Audio**: silencio o SFX libres de **Freesound** para probar los hooks.
Regla: **greybox primero, arte después**. Todo el código funciona con primitivas.

### 2. ¿Cómo estructurar el audio (víctimas suplicando + glitches)?
> ⚠️ **Fuente del audio (importante):** el diseño dice "grabaciones reales". Eso **no** se puede hacer: usar audio real de personas sufriendo es ilegal (derechos + material de gente real) y cruza el límite ético que tú mismo pusiste. Se logra el **mismo** efecto (o mejor) con **actores de voz** + **foley** + librerías con licencia (Freesound CC0, Epidemic, etc.). El sistema de abajo es idéntico; solo cambia de dónde sale el sample.

Arquitectura recomendada (Fase 4-5):
- **MetaSounds** por criatura: un MetaSound genera el grito/sirena con parámetros en runtime (pitch, tiempo, cantidad de glitch). Así "distorsionas" sin pre-renderizar 100 variantes.
- **Submix + Source Effects** para la capa de "ruptura de realidad": un `SoundSubmix` con `Submix Effect Chain` (bitcrusher, filtro, delay) cuyo *wet* se controla desde `USanityComponent::GetNormalized()` → a menos sanidad, más distorsión global.
- **Audio fantasma en respawn**: el `AOlasCheckpointManager::OnPlayerRespawned(EDeathCause)` ya te da el gancho. Suscribe un "AudioDirector" que reproduzca el lamento correspondiente a la causa de la muerte anterior.
- **Voz que te imita (Siren Head)**: pre-graba variantes con actor; NO uses la voz real del jugador. El efecto "esto suena como yo" se vende con procesamiento, no con captura real.
- Deja en `Build.cs` los módulos `MetasoundEngine`/`AudioMixer` comentados; descoméntalos al llegar a esta fase.

### 3. ¿Behavior Trees o AI custom para las criaturas?
**Mixto, según la criatura:**
- **Behavior Tree + Blackboard + AIPerception** para las que patrullan/persiguen/buscan: *Sticker Face, The Watcher, God of Birds, The Fugitive, Siren Head*. Es el estándar, se depura visualmente y encaja con el `AIPerceptionStimuliSource` que ya puse en el jugador.
- **C++ custom (set-piece scriptado)** para las que no "razonan": *Long Horse* (presagio), *Bridge Worm* (emboscada temporizada), *Cartoon Cat* (persecución que ignora geometría). Son máquinas de estados a medida.
- La base `AOlasCreature` sirve a ambos: trae un FSM + detección placeholder (`bUseBuiltInDetection`) que apagas cuando conectas un BT.

### 4. ¿Blueprint o C++ para el WaveManager y la progresión?
**C++ para el core, Blueprint para el contenido.** El `AOlasWaveManager` (C++) maneja estado/timers/activación — es lógica crítica, mejor tipada y testeable. La progresión es **data-driven** vía `UOlasWaveDataAsset`, así que ajustas olas/tiempos **sin recompilar**. Los enganches visuales (intro de ola, cambio de cielo, música) se hacen en Blueprint escuchando los delegates `OnWaveStarted/OnWaveCompleted/OnAllWavesCompleted`.

---

## ⚙️ Notas de rendimiento (objetivo 1080p/60)
- Lumen + Virtual Shadow Maps activados en `DefaultEngine.ini` (atmósfera). Vigila el coste en GPU media (RTX 3060).
- Criaturas: activa `Tick` solo cuando están activadas; la base ya evita trabajo si `!bActivated`.
- Draw calls < 1500/frame: usa Nanite en el entorno, instanciado para vegetación, y LODs en criaturas.

## 🗺️ Siguiente (Fase 2 — Wave 0)
Long Horse como aviso visual + Big Charlie (NPC amistoso) + primer checkpoint jugable end-to-end.

---
*Última actualización: 2026-07-21*
