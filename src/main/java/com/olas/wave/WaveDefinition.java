package com.olas.wave;

/**
 * Definicion de UNA ola (data-driven). Aqui se construye por codigo, pero podria
 * venir de un JSON/archivo sin tocar la logica del WaveManager.
 */
public final class WaveDefinition {

    public final int waveId;
    public final String displayName;
    public final String introCaption;

    public WaveDefinition(int waveId, String displayName, String introCaption) {
        this.waveId = waveId;
        this.displayName = displayName;
        this.introCaption = introCaption;
    }
}
