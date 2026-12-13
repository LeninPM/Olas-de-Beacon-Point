package com.olas.creatures;

/**
 * LONG HORSE (Ola 0) — BENEVOLO. No ataca ni persigue: solo esta ahi, observando,
 * como un presagio. Al ser no-hostil, su contacto nunca mata (ver bucle de contacto
 * en Main). Altisimo y delgado. Su presencia advierte: algo peor viene.
 */
public final class Creature_LongHorse extends Creature {

    public Creature_LongHorse(String id) {
        super(id);
        this.waveId = 0;
        this.threatLevel = 1;
        this.hostile = false; // no mata
        this.moveSpeed = 0f;  // no se mueve
        // Sin sentidos letales: no caza.
    }
}
