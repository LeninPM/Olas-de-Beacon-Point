# Proyecto: Juego Survival Horror — Olas de Trevor Henderson

**Estado:** Especificación Técnica en Progreso  
**Última actualización:** 2026-07-21  
**Autor:** Lenin (Java Backend / Game Dev)

---

## 📖 Concepto General

Juego **Survival Horror en primera persona** basado en el universo de Trevor Henderson (artista de horror digital). El jugador experimenta las "olas" de criaturas en el pequeño pueblo de **Beacon Point**, comenzando desde la Ola Cero (inofensivas) hasta la Ola 4 (mortales). El objetivo es **escapar del pueblo tras sobrevivir todas las olas**.

**Tonalidad:** Ominosa, inmersiva, sin combate tradicional — solo evasión, investigación y supervivencia.

---

## 🌊 Wave System (Sistema de Olas)

Basado en la clasificación oficial de Trevor Henderson. **12 olas totales** pero MVP incluye **Olas 0-4**.

### Progresión de Peligro

| Ola | Peligrosidad | Comportamiento | Ejemplo |
|-----|-------------|----------------|---------|
| **Wave 0** | Inofensiva | No atacan, pero crean atmósfera | [investigar fandom] |
| **Wave 1** | Débil/Agresiva | Persiguen pero son evadibles | [investigar fandom] |
| **Wave 2** | Peligrosa | Pueden matar, pero derrotables con táctica | [investigar fandom] |
| **Wave 3** | Extrema | Muy difícil de evadir, casi inevitable el Game Over | [investigar fandom] |
| **Wave 4** | Catastrófica | Final confrontation, escape total requerido | [investigar fandom] |

**Notas sobre Criaturas:**
- Cada ola incluye **2-4 tipos distintos** de criaturas (no todas iguales)
- **Long Horse** (benevolente, protector) puede servir como "guía visual"
- **Siren Head**, **Cartoon Cat**, **The Rake** — criaturas icónicas (investigar posición en olas)
- Todas las criaturas **totalmente únicas** (no modificables) — la personalidad/apariencia es canon

**[VERIFICAR EN FANDOM]:** Lista exacta de criaturas por ola en wikis especializadas

---

## 🎮 Mecánicas de Juego

### Jugador
- **Perspectiva:** Primera persona (FPS pero SIN armas)
- **Movimiento:** Caminar, correr (limitado por stamina), esconderse
- **Interacción:** Abrir puertas, investigar documentos/objetos, activar eventos narrativos

### Supervivencia
- **Evasión:** El jugador NO puede luchar. Solo escapar, esconderse, buscar refugio
- **Investigación:** Documentos/audios/ambientes revelan qué son las olas y por qué ocurren
- **Recursos:** Ninguno (no hay munición/comida). Supervivencia es 100% táctica de movimiento
- **Stamina:** Limit correr, mecánica para crear tensión

### Criaturas
- **Detección:** Ven/escuchan al jugador. Persiguen si lo detectan
- **Comportamiento:** Algunos patrullan, otros están estáticos, algunos aparecen repentinamente
- **Game Over:** Si una criatura de Wave 2+ te atrapa = muerte instantánea
- **Respawn:** Último checkpoint (antes de cada ola o salas clave)

### Narrativa Integrada
- **Logs/Documentos:** Historias de otras personas en Beacon Point, advertencias
- **Ambiente:** Pistas visuales sobre qué ola está llegando
- **Radio Alan Graves** (referencia a Scarewaves): Guía misteriosa por radio

---

## 🏗️ Arquitectura Técnica

### Stack Recomendado
| Componente | Recomendación | Razón |
|-----------|--------------|-------|
| **Motor** | Unreal Engine 5 | Mejor para horror realista, gráficos 1080p+ sin problemas |
| **Lenguaje Backend** | C++ | Game logic, enemigos IA, físicas, optimización |
| **Lenguaje Visual** | Blueprint (UE5) | Eventos, UI, cinematics, prototipado rápido |
| **Plataforma** | Windows PC | Single player, 1080p mínimo |
| **Gráficos** | Realistic 3D | Énfasis en criaturas + ambiente inquietante |
| **Audio** | Licencias online | No crear, usar assets existentes (Freesound, Epidemic Sound) |

### Arquitectura de Capas
```
UE5 Project
├── Source/
│   ├── Game/
│   │   ├── Character/PlayerCharacter.cpp (Jugador)
│   │   ├── Enemy/BaseCreature.cpp (IA de criaturas)
│   │   ├── Wave/WaveManager.cpp (Control de olas)
│   │   └── Interaction/InteractableActor.cpp
│   ├── UI/ (Blueprint)
│   │   ├── HUD_Main
│   │   └── UI_Pause
│   └── Narrative/ (Blueprint)
│       ├── DialogueSystem
│       └── EventTriggers
├── Content/
│   ├── Creatures/ (3D Models - [VERIFICAR ASSETS])
│   ├── Environments/ (Beacon Point)
│   ├── Audio/ (Descargado de licencias)
│   └── UI/ (Blueprints)
└── Config/
    ├── DefaultEngine.ini
    └── DefaultGame.ini
```

---

## 📍 Ubicación: Beacon Point

**Escenario:** Pueblo costero pequeño plagado por fenómenos sobrenaturales

### Áreas Clave (MVP)
1. **Playa/Acantilado** — Donde emergen las olas (zona inicial/final)
2. **Pueblo Principal** — Casas, tienda, gasolinera (exploración/refugio)
3. **Bosque** — Zona de transición, criaturas de wave 1-2
4. **Faro/Edificio Central** — Lore, radio Alan Graves, punto de escape final

**Tamaño:** ~2-3 km² de exploración navegable (no open world completo, sí lineal con ramificaciones)

---

## 🎯 Scope MVP (Fase 1)

### Objetivo
Jugador comienza en playa → sobrevive Waves 0-4 → escapa del pueblo

### Contenido
- ✅ 4-5 áreas explorable
- ✅ 8-10 tipos de criaturas (2 por ola)
- ✅ Sistema de olas funcional (progresión automática cada X minutos o evento)
- ✅ Mecánicas: movimiento, evasión, investigación, respawn
- ✅ 3-4 documentos/logs narrativos por ola
- ✅ Audio ambiental + música (licencias)
- ✅ UI básica (stamina, salud [si aplica], objetivo actual)
- ✅ 1 ending (escape exitoso)

### Lo que NO incluye MVP
- ❌ Múltiples finales
- ❌ Olas 5-12
- ❌ Combate
- ❌ Crafting/Inventario complejo
- ❌ Modo multijugador
- ❌ Criaturas propias (solo canon Henderson)

---

## 📋 Tareas Inmediatas (Antes de Opus)

1. **[INVESTIGAR FANDOM]** Lista exacta de criaturas en cada ola (priorizando waves 0-4)
   - Wikis clave: Ultimate Trevor Henderson Creature Wiki, Trevor Henderson All Creatures
   - Nota: Criaturas canon vs fanon (usar canon)

2. **[DISEÑO VISUAL]** Obtener/replicar diseños de criaturas (referencias de Henderson)
   - Assets existentes: ¿Licencias disponibles? ¿Necesita modelado custom?

3. **[NARRATIVA]** Definir diálogos/eventos clave para cada ola
   - ¿Qué aprende el jugador en wave 0, 1, 2, 3, 4?
   - ¿Cuál es el "giro" narrativo?

4. **[NIVELES]** Sketch de mapas (incluso en papel)
   - Dónde aparecen criaturas por ola
   - Puntos de escape/refugio

---

## 💾 Tecnologías a Profundizar

### C++ + Blueprint
- **C++ modules** para core logic (bajo nivel, performance)
- **Blueprint** para gameplay (iteración rápida)
- Integración UObject, AActor, ACharacter

### UE5 Specific
- **Nanite** para geometry (optimización visual)
- **Lumen** para iluminación dinámica (atmósfera horror)
- **MetaHuman** o custom rigs para criaturas humanoides
- **Behavior Trees** para IA de criaturas

### Performance Targets
- 1080p mínimo, idealmente 1440p
- 60 FPS en PC mid-range (RTX 3060 / RX 6600)
- Draw calls optimizados, sin drops durante oleadas

---

## 📚 Referencias & Fuentes

- **Wikis Oficiales:**
  - [Wave System - Ultimate Wiki](https://the-ultimate-trevor-henderson-creature.fandom.com/wiki/Wave_System)
  - [Wave System - All Creatures](https://trevor-henderson-all-creatures.fandom.com/wiki/Wave_System)
- **Novela Cannon:** Scarewaves (Trevor Henderson)
- **Portfolio:** Instagram del artista (@trevhendrson)

---

## 🔐 Notas de Seguridad
- **NO guardar credenciales, APIs, o datos sensibles** en este documento
- Lore y mecánicas públicos = OK. Datos del cliente BCP = NO.

---

## ⏭️ Siguiente Paso
Una vez verificadas las criaturas y definida narrativa, generar **documento JSON de estructura completa** para pasar a **Claude Opus** para implementación en UE5.

**Status:** ⏳ Esperando investigación del fandom + tu confirmación de scope
