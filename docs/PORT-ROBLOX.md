# Port a Roblox — Olas de Beacon Point

Guía para recrear este juego en **Roblox (Roblox Studio + Luau)**. El original está en
**Java 21 + jMonkeyEngine**; esto resume QUÉ es el juego, QUÉ sistemas ya están
diseñados y CÓMO traducir cada pieza a Roblox. El repo de referencia (lógica probada):
`https://github.com/LeninPM/Olas-de-Beacon-Point`.

---

## 1. Concepto
Survival-horror en **primera persona**, universo **Trevor Henderson**. **SIN combate**:
solo **evasión** — correr, esconderse, taparse la boca (aguantar la respiración),
agacharse. Mueres al contacto de una criatura (o por caída, vacío o **cordura a 0**);
respawneas en checkpoint gastando una "voluntad". Si se acaban las voluntades: GAME OVER.
Ambientación: noche cerrada, niebla, linterna. Narrador por radio: **Alan Graves**.

## 2. Mecánicas (todas ya diseñadas y validadas)
- **Jugador:** caminar/correr (sprint gasta **stamina**), saltar, **agacharse**,
  **taparse la boca** (deja de hacer ruido), esconderse.
- **Stamina:** se agota al correr (~5 s), se regenera; sin stamina no corres.
- **Cordura:** baja mientras algo te persigue (amenaza), se recupera a salvo. **A 0 = mueres.**
- **Sigilo:** las criaturas te detectan por **sentidos** distintos (ver abajo). Esconderte,
  no hacer ruido y romper la línea de visión importan según la criatura.
- **Refugio:** zona bajo techo que te protege de criaturas **aéreas**.
- **Olas 0–4** (data-driven): cada ola activa un set de criaturas; auto-avance por tiempo
  (la 4 es el escape final, sin tiempo).
- **3 finales** al llegar al faro (según cómo jugaste: sin morir / con muertes / cordura baja).
- **Documentos de lore** (tecla E) y **radio de Alan** por ola.

## 3. Las 10 criaturas (comportamiento = lo importante a portar)
| Ola | Criatura | Rasgo clave |
|---|---|---|
| 0 | **Long Horse** | benévola (presagio), no mata, estática |
| 0 | **Big Charlie** | benévola, no mata, estática |
| 1 | **Sticker Face** x2 | vista (con línea de visión) + oído; lenta |
| 1 | **The Watcher** | solo vista, cono estrecho; rápida |
| 2 | **God of Birds** | **aérea**: te detecta en todo el mapa salvo bajo **refugio** |
| 2 | **Fugitive** | **olfato**: esconderte no sirve, te huele; implacable |
| 3 | **Bridge Worm** | emboscada **telegrafiada**: se arma y tras ~3 s el contacto es letal |
| 3 | **Siren Head** | castiga el **ruido** (oído potente) + vista |
| 4 | **Cartoon Cat** | final imparable: percepción **omni** (ignora todo), más rápido que el sprint |
| 4 | **The Rake** | vista + oído, agazapado |

## 4. Arquitectura (patrones SOLID — replicar en Luau)
- **Strategy** → `Sense` (Sight/Hearing/Smell/Aerial/Omni): la criatura no sabe CÓMO se
  la detecta; cada sentido decide. En Roblox: un `ModuleScript` por sentido con
  `canDetect(pos, forward, target)`.
- **State (FSM)** → `CreatureState`: DORMANT/IDLE/CHASING/SEARCHING/RETURNING. SEARCHING =
  va a la última posición conocida un tiempo antes de rendirse.
- **Template Method** → `Creature` base con hooks `onActivated()`/`onCaught()`; cada
  criatura es una subclase (en Luau: tabla base + "herencia" por metatablas o composición).
- **Observer** → muerte del jugador y fin de ola notifican a oyentes.
- **Composition Root** → `Main` ensambla todo (en Roblox: un `Script` de arranque en
  ServerScriptService, con la lógica de servidor; input/HUD/cámara en LocalScript).

## 5. Mapa Java/jMonkeyEngine → Roblox
| jMonkeyEngine | Roblox |
|---|---|
| `BetterCharacterControl` (cápsula física) | `Humanoid` + `HumanoidRootPart` (WalkSpeed, JumpPower) |
| `flyCam` mouse-look | cámara en primera persona (`Camera.CameraType = Scriptable` o `LockFirstPerson`) |
| Ray + CollisionResults (línea de visión) | `workspace:Raycast(origin, dir, params)` |
| `setCullHint` para mostrar/ocultar | `Instance.Parent`/`Transparency`/`Enabled` o streaming |
| `AudioNode` (ambiente/latido/stinger) | `Sound` en `SoundService` (no-espacial) o en una Part (espacial) |
| `FogFilter` + luces bajas | `Lighting.FogEnd`/`FogColor`, `ClockTime`, `Atmosphere`, `Brightness` bajo |
| SpotLight linterna | `SpotLight` en la cámara/cabeza, seguida por `RenderStepped` |
| HUD `BitmapText` | `ScreenGui` + `TextLabel`/barras (`Frame`) |
| Cajas (`Box`) para siluetas | `Part`/`MeshPart` agrupadas en un `Model` por criatura |
| Checkpoints / respawn | `RespawnLocation` o teletransporte manual del HRP |
| Bucle `simpleUpdate(tpf)` | `RunService.Heartbeat`/`Stepped` (servidor) y `RenderStepped` (cliente) |

**Clave de red (Roblox es cliente-servidor):** la IA de criaturas, la detección, el daño,
la cordura y las olas van en el **servidor** (autoridad). El input, la cámara, la linterna
y el HUD van en el **cliente** (LocalScript), comunicados por **RemoteEvents**. Esto NO
existe en el original (todo era un solo proceso), es lo primero a decidir en el port.

## 6. Cómo seguir en el chat de Roblox (plan sugerido)
1. **Esqueleto:** proyecto en Studio, carpetas en ServerScriptService / ReplicatedStorage /
   StarterPlayerScripts. Decidir la frontera servidor/cliente.
2. **Jugador:** primera persona, WASD (ya lo da Roblox), sprint+stamina, agacharse,
   taparse la boca, esconderse. HUD básico.
3. **Una criatura + un sentido:** Sticker Face con vista por `Raycast` + FSM (chase/search).
4. **Olas data-driven** y el resto de criaturas/sentidos (reusar la tabla de arriba).
5. **Cordura, refugio, checkpoints, 3 finales, documentos, radio.**
6. **Atmósfera** (niebla/oscuridad/linterna) y **audio**.

> Replica primero la LÓGICA (como en el original: lógica → luego diseño/arte). Los modelos,
> texturas y audio final van al final. Para audio: foley/librerías con licencia o Roblox
> Audio; **nunca audio real de víctimas**.

---
*Este doc vive en el repo del original como referencia para el port. El chat de Roblox es
un proyecto aparte.*
