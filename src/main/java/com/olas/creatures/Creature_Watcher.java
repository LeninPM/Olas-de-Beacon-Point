package com.olas.creatures;

import com.olas.creatures.senses.SightSense;

/**
 * THE WATCHER (Ola 1) — mecanica de sigilo. Detecta SOLO por vista (cono largo y
 * estrecho, con linea de vision): mientras no te vea, no te caza. Si te ve, te
 * persigue rapido. Para escapar hay que romper su linea de vision (cobertura o
 * agacharse), no solo correr.
 */
public final class Creature_Watcher extends Creature {

    public Creature_Watcher(String id) {
        super(id);
        this.waveId = 1;
        this.threatLevel = 4;
        this.hostile = true;
        this.contactRadius = 2.0f;
        this.moveSpeed = 5f;     // rapido cuando te ve; rompe su vision para perderlo
        this.searchDuration = 7f; // insiste: te busca mas tiempo tras perderte

        // Solo vista: largo alcance, cono estrecho, depende de linea de vision.
        senses.add(new SightSense(28f, 45f));
    }
}
