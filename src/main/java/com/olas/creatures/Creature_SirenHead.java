package com.olas.creatures;

import com.olas.creatures.senses.HearingSense;
import com.olas.creatures.senses.SightSense;

/**
 * SIREN HEAD (Ola 3) — depredador de SONIDO. Te OYE desde muy lejos si haces ruido
 * (correr sin contener la respiracion). Mantente en silencio (camina, agachate o
 * conten el aliento) para no delatarte. Tambien te ve si te acercas en su cono.
 * Rapido y persistente cuando te detecta.
 */
public final class Creature_SirenHead extends Creature {

    public Creature_SirenHead(String id) {
        super(id);
        this.waveId = 3;
        this.threatLevel = 6;
        this.hostile = true;
        this.contactRadius = 2.0f;
        this.moveSpeed = 6f;
        this.searchDuration = 8f; // insiste tras oirte

        senses.add(new HearingSense(30f));    // te oye correr de muy lejos
        senses.add(new SightSense(25f, 50f));  // y te ve si entras en su cono
    }
}
