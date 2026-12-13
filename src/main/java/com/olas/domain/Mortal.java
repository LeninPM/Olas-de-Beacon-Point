package com.olas.domain;

import com.olas.core.DeathCause;

/**
 * Lo que el CONTACTO letal necesita de un actor (SOLID: ISP + DIP).
 * La criatura mata a traves de esta interfaz, sin conocer la clase del jugador.
 */
public interface Mortal {

    /** Mata al instante con la causa dada (idempotente en el implementador). */
    void killInstantly(DeathCause cause);

    boolean isAlive();
}
