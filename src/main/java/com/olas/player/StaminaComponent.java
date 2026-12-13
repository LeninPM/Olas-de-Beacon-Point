package com.olas.player;

/**
 * Stamina: drena al correr, se agota y se regenera (composicion, no herencia).
 * Mismos numeros que la version C++/UE5.
 */
public final class StaminaComponent {

    private final float max = 100f;
    private final float drainRate = 20f;        // por segundo corriendo
    private final float regenRate = 10f;        // por segundo en reposo
    private final float regenDelay = 1f;        // espera antes de regenerar
    private final float exhaustRecovery = 25f;  // umbral para salir de "agotado"

    private float current = 100f;
    private float timeSinceDrain = 0f;
    private boolean sprinting = false;
    private boolean exhausted = false;

    public void setSprinting(boolean s) {
        this.sprinting = s;
    }

    /** Puede correr si no esta agotado y le queda algo. */
    public boolean canSprint() {
        return !exhausted && current > 0f;
    }

    public void update(float tpf) {
        if (sprinting && current > 0f) {
            current = Math.max(0f, current - drainRate * tpf);
            timeSinceDrain = 0f;
            if (current <= 0f) {
                exhausted = true;
            }
        } else {
            timeSinceDrain += tpf;
            if (timeSinceDrain >= regenDelay) {
                current = Math.min(max, current + regenRate * tpf);
            }
            if (exhausted && current >= exhaustRecovery) {
                exhausted = false;
            }
        }
    }

    public float normalized() {
        return current / max;
    }

    public boolean isExhausted() {
        return exhausted;
    }

    public void resetToFull() {
        current = max;
        exhausted = false;
        timeSinceDrain = 0f;
    }
}
