package com.olas.creatures;

import com.olas.creatures.senses.HearingSense;
import com.olas.creatures.senses.SightSense;

/**
 * THE RAKE (Ola 4) — acosador terrestre, veloz. Caza por vista (cono amplio, con
 * linea de vision) y oido. Mas lento que tu sprint, asi que puedes sacarle algo de
 * distancia y romper su vision; pero sumado a Cartoon Cat en el escape final, es
 * presion extra camino del faro.
 */
public final class Creature_TheRake extends Creature {

    public Creature_TheRake(String id) {
        super(id);
        this.waveId = 4;
        this.threatLevel = 7;
        this.hostile = true;
        this.contactRadius = 2.0f;
        this.moveSpeed = 9f;       // rapido, pero bajo tu sprint (11)
        this.searchDuration = 9f;   // persistente

        senses.add(new SightSense(22f, 60f));  // cono amplio con linea de vision
        senses.add(new HearingSense(20f));      // y te oye correr
    }
}
