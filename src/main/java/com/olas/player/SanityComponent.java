package com.olas.player;

/**
 * Cordura: baja mientras una amenaza acecha, se recupera cuando no hay peligro.
 * A futuro alimenta post-proceso y audio dinamico.
 */
public final class SanityComponent {

    private final float max = 100f;
    private final float threatDrain = 5f; // por segundo bajo amenaza
    private final float regenRate = 2f;   // por segundo a salvo

    private float current = 100f;

    public void drain(float tpf) {
        current = Math.max(0f, current - threatDrain * tpf);
    }

    public void regen(float tpf) {
        current = Math.min(max, current + regenRate * tpf);
    }

    public float normalized() {
        return current / max;
    }

    public void resetToFull() {
        current = max;
    }
}
