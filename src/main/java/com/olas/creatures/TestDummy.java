package com.olas.creatures;

import com.olas.creatures.senses.HearingSense;
import com.olas.creatures.senses.SightSense;

/**
 * Criatura de PRUEBA (no canon). Valida contacto letal, deteccion por sentidos y
 * respawn sin assets. Ejemplo del patron: una subclase solo ajusta config y
 * compone sus sentidos; NO reimplementa la logica de deteccion.
 */
public final class TestDummy extends Creature {

    public TestDummy(String id) {
        super(id);
        this.waveId = 0;        // Wave 0 => activa desde el inicio (solo para probar)
        this.threatLevel = 2;
        this.hostile = true;    // contacto = muerte
        this.contactRadius = 2.0f;
        this.moveSpeed = 4f;    // te persigue (mas lento que correr: puedes escapar)

        // Sentidos compuestos aqui (Strategy): ve y oye.
        senses.add(new SightSense(20f, 60f));
        senses.add(new HearingSense(15f));
    }

    @Override
    protected void onActivated() {
        System.out.println("[Olas] TestDummy activada: algo se acerca.");
    }
}
