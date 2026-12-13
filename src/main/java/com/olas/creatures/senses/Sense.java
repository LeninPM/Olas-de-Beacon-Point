package com.olas.creatures.senses;

import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/**
 * PATRON STRATEGY — un "sentido" de deteccion intercambiable.
 *
 * Cada sentido es su propia clase; la criatura solo compone una lista de sentidos
 * y pregunta {@link #canDetect}. Anadir un sentido nuevo = crear una clase nueva,
 * sin tocar la criatura ni los demas sentidos (SOLID: OCP). El objetivo se consulta
 * via {@link Perceivable} (DIP): el sentido no conoce la clase concreta del jugador.
 */
public interface Sense {

    /**
     * @param observerPos     posicion del observador (la criatura)
     * @param observerForward direccion a la que mira el observador (para la Vista)
     * @param target          objetivo a percibir
     * @return true si este sentido percibe al objetivo
     */
    boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target);

    /** Nombre legible para debug/HUD. */
    default String label() {
        return getClass().getSimpleName();
    }

    /**
     * Inyecta la comprobacion de linea de vision del mundo. Por defecto no-op:
     * solo los sentidos que la necesitan (la Vista) la usan.
     */
    default void setLineOfSight(LineOfSightChecker los) {
    }
}
