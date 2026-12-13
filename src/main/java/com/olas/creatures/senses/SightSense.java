package com.olas.creatures.senses;

import com.jme3.math.FastMath;
import com.jme3.math.Vector3f;
import com.olas.domain.Perceivable;

/** VISTA: cono frontal + alcance. La bloquea el sigilo (isHiddenFromSight). */
public final class SightSense implements Sense {

    private final float range;
    private final float halfAngleDeg;
    private LineOfSightChecker los; // inyectada por el mundo (opcional)

    public SightSense(float range, float halfAngleDeg) {
        this.range = range;
        this.halfAngleDeg = halfAngleDeg;
    }

    public SightSense() {
        this(20f, 60f);
    }

    @Override
    public void setLineOfSight(LineOfSightChecker los) {
        this.los = los;
    }

    @Override
    public boolean canDetect(Vector3f observerPos, Vector3f observerForward, Perceivable target) {
        if (!target.isPerceivable() || target.isHiddenFromSight()) {
            return false; // escondido = invisible para la Vista
        }
        Vector3f toTarget = target.getPerceptionLocation().subtract(observerPos);
        if (toTarget.length() > range) {
            return false;
        }
        float cosHalf = FastMath.cos(halfAngleDeg * FastMath.DEG_TO_RAD);
        if (observerForward.normalize().dot(toTarget.normalize()) < cosHalf) {
            return false; // fuera del cono de vision
        }
        // Linea de vision: si hay un obstaculo en medio, no lo ve.
        return los == null || los.hasLineOfSight(observerPos, target.getPerceptionLocation());
    }
}
