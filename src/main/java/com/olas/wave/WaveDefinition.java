package com.olas.wave;

/**
 * Definicion de UNA ola (data-driven). Aqui se construye por codigo, pero podria
 * venir de un JSON/archivo sin tocar la logica del WaveManager.
 */
public final class WaveDefinition {

    public final int waveId;
    public final String displayName;
    public final String introCaption;
    /** Segundos hasta avanzar sola a la siguiente ola. 0 = no avanza (espera trigger). */
    public final float autoAdvanceSeconds;

    public WaveDefinition(int waveId, String displayName, String introCaption, float autoAdvanceSeconds) {
        this.waveId = waveId;
        this.displayName = displayName;
        this.introCaption = introCaption;
        this.autoAdvanceSeconds = autoAdvanceSeconds;
    }

    public WaveDefinition(int waveId, String displayName, String introCaption) {
        this(waveId, displayName, introCaption, 0f);
    }
}
