package com.olas.creatures;

import com.jme3.math.Vector3f;
import com.olas.core.CreatureState;
import com.olas.domain.Perceivable;

/**
 * BRIDGE WORM (Ola 3) — emboscada TELEGRAFIADA. No persigue: aguarda en su zona.
 * Cuando entras en su radio de disparo, EMERGE y se arquea (aviso de unos segundos,
 * estado CHASING). Si sigues en su radio de aplastamiento cuando cae -> muerte.
 * Puedes salvarte si sales de su zona durante el aviso. Si te alejas, se retrae.
 */
public final class Creature_BridgeWorm extends Creature {

    private static final float TRIGGER_RADIUS = 10f; // distancia a la que empieza a emerger
    private static final float TELEGRAPH = 3f;        // segundos de aviso antes de aplastar

    private boolean armed = false;
    private float timer = 0f;
    private boolean lethalNow = false;

    public Creature_BridgeWorm(String id) {
        super(id);
        this.waveId = 3;
        this.threatLevel = 6;
        this.hostile = true;
        this.contactRadius = 6f; // zona de aplastamiento
        this.moveSpeed = 0f;     // no se mueve: embosca en su sitio
    }

    /** Al (re)activarse su ola, empieza "retraido" y sin aviso en curso. */
    @Override
    protected void onActivated() {
        armed = false;
        timer = 0f;
        lethalNow = false;
    }

    @Override
    public CreatureState think(Perceivable target, float tpf) {
        // Defensa en profundidad: si no esta activa, nunca arma ni mata.
        if (!active) {
            armed = false;
            timer = 0f;
            lethalNow = false;
            return state;
        }
        float dist = horizontalDistance(target.getPerceptionLocation());
        if (dist <= TRIGGER_RADIUS) {
            if (!armed) {
                armed = true;
                timer = 0f;
                setState(CreatureState.CHASING); // emergiendo / arqueandose (aviso)
            } else {
                timer += tpf;
                if (timer >= TELEGRAPH) {
                    lethalNow = true; // cae y aplasta mientras sigas en su radio
                }
            }
        } else {
            // Saliste de su zona: se retrae y reinicia el aviso.
            armed = false;
            timer = 0f;
            lethalNow = false;
            setState(CreatureState.IDLE);
        }
        return state;
    }

    /** Solo mata tras completar el aviso (y mientras sigas en su radio de contacto). */
    @Override
    public boolean isAttacking() {
        return lethalNow;
    }

    private float horizontalDistance(Vector3f p) {
        float dx = position.x - p.x;
        float dz = position.z - p.z;
        return (float) Math.sqrt(dx * dx + dz * dz);
    }
}
