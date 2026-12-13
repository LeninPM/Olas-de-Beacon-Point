package com.olas.creatures.senses;

import com.jme3.math.FastMath;
import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/** VISTA: cono frontal + alcance. La bloquea el sigilo (isHiddenFromSight). */
public final class SightSense implements Sense {

    private final float range;
    private final float halfAngleDeg;

    public SightSense(float range, float halfAngleDeg) {
        this.range = range;
        this.halfAngleDeg = halfAngleDeg;
    }

    public SightSense() {
        this(20f, 60f);
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable() || target.isHiddenFromSight()) {
            return false;
        }
        Vector3f toTarget = target.getPerceptionLocation().subtract(observerPos);
        if (toTarget.length() > range) {
            return false;
        }
        float cosHalf = FastMath.cos(halfAngleDeg * FastMath.DEG_TO_RAD);
        return observerForward.normalize().dot(toTarget.normalize()) >= cosHalf;
        // NOTA: falta la linea de vision (raycast). Se anade cuando haya geometria que bloquee.
    }
}
