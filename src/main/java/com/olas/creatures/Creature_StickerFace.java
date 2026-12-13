package com.olas.creatures;

import com.olas.creatures.senses.HearingSense;
import com.olas.creatures.senses.SightSense;

/**
 * STICKER FACE (Ola 1) — primer depredador real, pero DEBIL y lento: te persigue
 * por vista u oido y, si te toca, mueres; pero corriendo lo dejas atras.
 * Ensena la mecanica basica de evasion.
 */
public final class Creature_StickerFace extends Creature {

    public Creature_StickerFace(String id) {
        super(id);
        this.waveId = 1;
        this.threatLevel = 3;
        this.hostile = true;
        this.contactRadius = 2.0f;
        this.moveSpeed = 2.5f;   // lento: se escapa corriendo
        this.searchDuration = 4f; // busca poco y se rinde

        // Caza por vista (cono amplio) u oido.
        senses.add(new SightSense(18f, 70f));
        senses.add(new HearingSense(14f));
    }
}
