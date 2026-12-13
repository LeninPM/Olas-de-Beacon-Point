package com.olas.creatures;

import com.olas.creatures.senses.AerialSense;

/**
 * GOD OF BIRDS (Ola 2) — depredador aereo. Desde el cielo te ve en CASI todo el
 * mapa, en cualquier direccion, sin importar cobertura ni sigilo: agacharse no
 * sirve. La UNICA forma de escapar es meterte bajo techo (refugio). Fuera del
 * refugio siempre te caza; si te refugias, te pierde pronto y se marcha.
 */
public final class Creature_GodOfBirds extends Creature {

    public Creature_GodOfBirds(String id) {
        super(id);
        this.waveId = 2;
        this.threatLevel = 5;
        this.hostile = true;
        this.contactRadius = 2.5f;
        this.moveSpeed = 10f;      // casi tan rapido como tu sprint: no lo pierdes solo corriendo
        this.searchDuration = 3f;   // si te refugias, se rinde rapido y se va

        senses.add(new AerialSense(200f)); // todo el mapa (diagonal ~70): la UNICA escapatoria es el refugio
    }
}
