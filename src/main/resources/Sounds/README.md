# Sonidos — Olas de Beacon Point

Estos `.wav` son **placeholders sintetizados** (mono, 16-bit, 44100 Hz), generados de
forma procedural para que el sistema de audio ya suene. **Hay que sustituirlos** por
foley/librerías con licencia (o grabaciones propias) de cara al pulido.

> ⚠️ Nunca usar audio real de víctimas ni material sin licencia. Solo foley, síntesis,
> actores de doblaje o librerías con licencia explícita.

| Archivo | Uso | Bucle | Descripción del placeholder |
|---|---|---|---|
| `ambient_wind.wav` | Ambiente de fondo, siempre | Sí | Ruido marrón filtrado grave con oleaje lento (viento/costa). |
| `heartbeat.wav` | Latido; sube de volumen cuando algo te persigue | Sí | Lub-dub grave (~52 lpm). |
| `detection.wav` | "Stinger" al pasar de a salvo a detectado | No | Cluster disonante ascendente + chasquido. |
| `death.wav` | Golpe al morir | No | Tono grave descendente + ráfaga de ruido. |

## Cómo se cargan
`com.olas.audio.SoundSystem` los busca por ruta de classpath `Sounds/<archivo>.wav`.
La carga es **tolerante a fallos**: si un archivo no está, ese sonido queda desactivado
(no-op) y el juego no crashea. Basta con dejar el `.wav` aquí para que suene.

Para regenerar los placeholders: ver `WavGen.java` (generador de un solo uso, fuera del repo).
