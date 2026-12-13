package com.olas.creatures.senses;

import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/**
 * SENTIDO ABSOLUTO (Cartoon Cat): te detecta SIEMPRE que estes vivo dentro de un
 * alcance enorme. Ignora cono, linea de vision, sigilo, refugio... todo (logica de
 * cartoon: atraviesa paredes). No hay forma de "despistarlo": solo huir al faro.
 */
public final class OmniSense implements Sense {

    private final float range;

    public OmniSense(float range) {
        this.range = range;
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable()) {
            return false;
        }
        return observerPos.distance(target.getPerceptionLocation()) <= range;
    }

    @Override
    public String label() {
        return "absoluta";
    }
}
