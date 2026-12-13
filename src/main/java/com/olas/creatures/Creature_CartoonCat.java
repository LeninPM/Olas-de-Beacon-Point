package com.olas.creatures;

import com.olas.creatures.senses.OmniSense;

/**
 * CARTOON CAT (Ola 4) — el FINAL BOSS. "Untested limitations": no es evadible.
 * Te detecta SIEMPRE (OmniSense: ignora sigilo, cobertura, refugio y linea de
 * vision) y es mas rapido que tu sprint. No se puede luchar ni despistar: el unico
 * objetivo es CORRER AL FARO antes de que te alcance.
 */
public final class Creature_CartoonCat extends Creature {

    public Creature_CartoonCat(String id) {
        super(id);
        this.waveId = 4;
        this.threatLevel = 10;
        this.hostile = true;
        this.contactRadius = 2.5f;
        this.moveSpeed = 12f;       // mas rapido que tu sprint (11): no lo pierdes corriendo
        this.searchDuration = 999f;  // nunca se rinde (ademas siempre te detecta)

        senses.add(new OmniSense(200f)); // todo el mapa, pase lo que pase
    }
}
