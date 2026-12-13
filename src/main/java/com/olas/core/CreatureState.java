package com.olas.core;

/**
 * Estado del FSM (maquina de estados) de una criatura. La IA concreta decide las
 * transiciones; el resto del juego solo lee el estado para animacion/audio/gameplay.
 */
public enum CreatureState {
    DORMANT,    // Aun no activada por su ola
    IDLE,       // Activa, sin detectar al jugador
    PATROLLING,
    SUSPICIOUS, // Detecto algo, investigando
    ALERTED,
    CHASING,    // Persecucion activa
    SEARCHING,  // Perdio al jugador, buscando
    RETURNING   // Volviendo a su zona
}
