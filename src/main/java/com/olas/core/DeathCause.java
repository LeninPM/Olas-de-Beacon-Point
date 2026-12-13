package com.olas.core;

/**
 * Causa de la muerte del jugador. Permite al sistema de respawn elegir el
 * "audio fantasma" correcto (eco de la muerte anterior).
 */
public enum DeathCause {
    UNKNOWN,
    CREATURE_CONTACT,
    FALL,
    ENVIRONMENTAL,
    SANITY // la cordura llego a 0: te quiebras
}
