package com.olas.creatures;

import com.olas.creatures.senses.HearingSense;
import com.olas.creatures.senses.SmellSense;

/**
 * THE FUGITIVE (Ola 2) — persecucion implacable. Te rastrea por OLFATO (atraviesa
 * paredes, ignora el sigilo) y por oido. Esconderte tras cobertura NO lo despista:
 * la unica forma de perderlo es poner distancia (salir de su alcance de olfato).
 * Rapido y persistente: te busca mucho tiempo antes de rendirse.
 */
public final class Creature_Fugitive extends Creature {

    public Creature_Fugitive(String id) {
        super(id);
        this.waveId = 2;
        this.threatLevel = 5;
        this.hostile = true;
        this.contactRadius = 2.0f;
        this.moveSpeed = 8f;       // rapido; se le escapa corriendo, no caminando
        this.searchDuration = 10f;  // implacable: insiste mucho

        senses.add(new SmellSense(16f));  // te huele aunque te escondas
        senses.add(new HearingSense(18f)); // y te oye correr de lejos
    }
}
