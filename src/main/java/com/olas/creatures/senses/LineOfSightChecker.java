package com.olas.creatures.senses;

import com.jme3.math.Vector3f;

/**
 * Capacidad de "ver" sin obstaculos entre dos puntos. La inyecta el composition
 * root (Main), que es quien conoce la geometria del mundo. Asi el sentido Vista
 * puede comprobar linea de vision sin acoplarse a la escena (DIP).
 */
@FunctionalInterface
public interface LineOfSightChecker {

    /** @return true si NADA bloquea la linea entre from y to. */
    boolean hasLineOfSight(Vector3f from, Vector3f to);
}
