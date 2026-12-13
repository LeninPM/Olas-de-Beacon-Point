package com.olas.creatures.senses;

import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/** OLFATO: alcance corto. Atraviesa paredes e IGNORA el sigilo (The Fugitive). */
public final class SmellSense implements Sense {

    private final float range;

    public SmellSense(float range) {
        this.range = range;
    }

    public SmellSense() {
        this(8f);
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable()) {
            return false;
        }
        return observerPos.distance(target.getPerceptionLocation()) <= range;
    }
}
