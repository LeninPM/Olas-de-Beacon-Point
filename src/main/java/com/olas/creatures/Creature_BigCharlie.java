package com.olas.creatures;

/**
 * BIG CHARLIE (Ola 0) — BENEVOLO (falsa seguridad). Criatura grande y aparentemente
 * amigable; no ataca ni persigue. Al ser no-hostil, su contacto nunca mata. Grande
 * y bajo. Inquietante, pero inofensivo... por ahora.
 */
public final class Creature_BigCharlie extends Creature {

    public Creature_BigCharlie(String id) {
        super(id);
        this.waveId = 0;
        this.threatLevel = 0;
        this.hostile = false; // no mata
        this.moveSpeed = 0f;  // no se mueve
    }
}
