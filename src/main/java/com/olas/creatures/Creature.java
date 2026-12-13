package com.olas.creatures;

import com.jme3.math.Vector3f;
import com.jme3.scene.Geometry;
import com.jme3.scene.Spatial;
import com.olas.core.CreatureState;
import com.olas.creatures.senses.LineOfSightChecker;
import com.olas.creatures.senses.Sense;
import com.olas.domain.Mortal;
import com.olas.domain.Perceivable;

import java.util.ArrayList;
import java.util.List;

/**
 * Clase base de TODAS las criaturas. Responsabilidades de la base:
 *  - Identidad/config (id, ola, amenaza, hostilidad).
 *  - Deteccion DELEGADA a sus {@link Sense} (Strategy): la criatura no sabe COMO se detecta.
 *  - Contacto letal via interfaz {@link Mortal} (DIP): no conoce la clase del jugador.
 *  - FSM minimo (estado).
 *  - Hooks {@link #onActivated()} / {@link #onCaught()} para que las subclases
 *    extiendan sin reescribir (Template Method).
 */
public class Creature {

    protected final String id;
    protected int waveId = 0;
    protected int threatLevel = 0;
    protected boolean hostile = true;
    protected float contactRadius = 2.0f;
    protected float moveSpeed = 0f; // 0 = estatica (la base no se mueve; las que cazan lo suben)

    protected final List<Sense> senses = new ArrayList<>();

    protected final Vector3f position = new Vector3f();
    protected final Vector3f forward = new Vector3f(0f, 0f, 1f);

    protected CreatureState state = CreatureState.DORMANT;
    protected boolean active = false;

    // --- Memoria de busqueda (estado SEARCHING) ---
    protected float searchDuration = 5f;          // segundos buscando antes de rendirse
    private final Vector3f lastKnownTarget = new Vector3f();
    private boolean hasLastKnown = false;
    private float searchTimer = 0f;
    private final Vector3f homePosition = new Vector3f();
    private boolean homeSet = false;

    private Geometry spatial; // visual (se asigna al construir la escena)

    public Creature(String id) {
        this.id = id;
    }

    // ----- Activacion por ola -----

    public void setActive(boolean newActive) {
        if (active == newActive) {
            return;
        }
        active = newActive;
        updateVisibility();
        if (active) {
            setState(CreatureState.IDLE);
            onActivated();
        } else {
            setState(CreatureState.DORMANT);
        }
    }

    public boolean isActive() {
        return active;
    }

    /** Devuelve la criatura a su posicion/estado inicial (para reiniciar la partida). */
    public void resetToHome() {
        if (homeSet) {
            position.set(homePosition);
            if (spatial != null) {
                spatial.setLocalTranslation(position);
            }
        }
        forward.set(0f, 0f, 1f);
        hasLastKnown = false;
        searchTimer = 0f;
        active = false;
        setState(CreatureState.DORMANT);
        updateVisibility();
    }

    /** Llamado cada frame por el bucle del juego mientras esta activa. */
    public void update(float tpf) {
        // La base no se mueve; las subclases/IA (Fase 3) sobrescriben.
    }

    /**
     * "Cerebro" por frame (FSM minima). Decide estado y movimiento:
     *  - Si percibe al objetivo -> CHASING (va hacia el y recuerda su posicion).
     *  - Si lo pierde -> SEARCHING: va a la ultima posicion conocida un tiempo;
     *    si llega o se agota searchDuration sin reencontrarlo -> se rinde.
     *  - Al rendirse -> RETURNING a su sitio; al llegar -> IDLE.
     * @return el estado resultante (lo usa el bucle para cordura/HUD).
     */
    public CreatureState think(Perceivable target, float tpf) {
        if (sensesTarget(target)) {
            lastKnownTarget.set(target.getPerceptionLocation());
            hasLastKnown = true;
            searchTimer = 0f;
            setState(CreatureState.CHASING);
            moveToward(lastKnownTarget, tpf);
        } else if (state == CreatureState.CHASING || state == CreatureState.SEARCHING) {
            setState(CreatureState.SEARCHING);
            searchTimer += tpf;
            if (hasLastKnown) {
                moveToward(lastKnownTarget, tpf);
                boolean reached = position.distance(lastKnownTarget) <= 1.0f;
                if (reached || searchTimer >= searchDuration) {
                    giveUp();
                }
            } else {
                giveUp();
            }
        } else if (state == CreatureState.RETURNING) {
            moveToward(homePosition, tpf);
            if (position.distance(homePosition) <= 0.5f) {
                setState(CreatureState.IDLE);
            }
        }
        return state;
    }

    private void giveUp() {
        hasLastKnown = false;
        searchTimer = 0f;
        setState(homeSet ? CreatureState.RETURNING : CreatureState.IDLE);
    }

    // ----- Deteccion (Strategy) -----

    /** True si ALGUNO de sus sentidos percibe al objetivo. */
    public boolean sensesTarget(Perceivable target) {
        for (Sense sense : senses) {
            if (sense.canDetect(position, forward, target)) {
                return true;
            }
        }
        return false;
    }

    /** El composition root inyecta la linea de vision del mundo en los sentidos. */
    public void injectLineOfSight(LineOfSightChecker los) {
        for (Sense sense : senses) {
            sense.setLineOfSight(los);
        }
    }

    /** True si el objetivo esta dentro del radio de contacto letal. */
    public boolean isContacting(Vector3f targetPosition) {
        return position.distance(targetPosition) <= contactRadius;
    }

    /**
     * Avanza hacia un punto (persecucion simple en el plano XZ). Si moveSpeed es 0
     * no hace nada (criatura estatica). Placeholder hasta el pathfinding de Fase 3.
     */
    public void moveToward(Vector3f targetPosition, float tpf) {
        if (moveSpeed <= 0f) {
            return;
        }
        Vector3f dir = targetPosition.subtract(position);
        dir.y = 0f;
        float dist = dir.length();
        if (dist > 0.05f) {
            dir.normalizeLocal();
            forward.set(dir);
            float step = Math.min(moveSpeed * tpf, dist);
            setPosition(position.add(dir.multLocal(step)));
        }
    }

    // ----- Hooks (Template Method) -----

    protected void onActivated() {
    }

    protected void onCaught() {
    }

    // ----- Estado -----

    public void setState(CreatureState newState) {
        this.state = newState;
    }

    public CreatureState getState() {
        return state;
    }

    /**
     * True si en ESTE instante su contacto es letal. Por defecto, cuando persigue
     * de verdad (CHASING). Las criaturas con ataque telegrafiado (Bridge Worm) lo
     * redefinen para matar solo tras su aviso.
     */
    public boolean isAttacking() {
        return state == CreatureState.CHASING;
    }

    // ----- Config / posicion -----

    public String getId() {
        return id;
    }

    public int getWaveId() {
        return waveId;
    }

    public boolean isHostile() {
        return hostile;
    }

    public Vector3f getPosition() {
        return position;
    }

    public void setPosition(Vector3f p) {
        if (!homeSet) {
            homePosition.set(p); // la primera colocacion (spawn) fija su "casa"
            homeSet = true;
        }
        position.set(p);
        if (spatial != null) {
            spatial.setLocalTranslation(position);
        }
    }

    /** Orienta la criatura para que "mire" hacia un punto (solo plano XZ). */
    public void faceToward(Vector3f point) {
        Vector3f dir = point.subtract(position);
        dir.y = 0f;
        if (dir.lengthSquared() > 0.0001f) {
            forward.set(dir.normalizeLocal());
        }
    }

    public void setSpatial(Geometry g) {
        this.spatial = g;
        updateVisibility();
    }

    /** Oculta la criatura mientras no esta activa (aparece al empezar su ola). */
    private void updateVisibility() {
        if (spatial != null) {
            spatial.setCullHint(active ? Spatial.CullHint.Dynamic : Spatial.CullHint.Always);
        }
    }
}
