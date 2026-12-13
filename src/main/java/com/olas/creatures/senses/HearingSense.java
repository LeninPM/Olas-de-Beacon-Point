package com.olas.creatures.senses;

import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/** OIDO: alcance esferico; solo detecta si el objetivo esta generando ruido. */
public final class HearingSense implements Sense {

    private final float range;

    public HearingSense(float range) {
        this.range = range;
    }

    public HearingSense() {
        this(15f);
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable() || !target.isEmittingNoise()) {
            return false;
        }
        return observerPos.distance(target.getPerceptionLocation()) <= range;
    }
}
