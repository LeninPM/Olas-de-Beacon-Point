package com.olas.creatures.senses;

import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/**
 * VISTA AEREA (God of Birds): desde el cielo te ve en CUALQUIER direccion dentro
 * de su alcance (sin cono ni linea de vision), salvo que estes a cubierto bajo
 * techo. Agacharse o esconderse NO sirve; solo el refugio te salva.
 */
public final class AerialSense implements Sense {

    private final float range;

    public AerialSense(float range) {
        this.range = range;
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable() || target.isSheltered()) {
            return false;
        }
        return observerPos.distance(target.getPerceptionLocation()) <= range;
    }

    @Override
    public String label() {
        return "aerea";
    }
}
