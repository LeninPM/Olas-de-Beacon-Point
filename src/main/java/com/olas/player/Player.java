package com.olas.player;

import com.jme3.bullet.control.BetterCharacterControl;
import com.jme3.math.Vector3f;
import com.jme3.renderer.Camera;
import com.olas.core.DeathCause;
import com.olas.domain.Mortal;
import com.olas.domain.Perceivable;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Consumer;

/**
 * Jugador en primera persona. SIN combate: moverse, correr, esconderse, contener
 * la respiracion. El contacto con una criatura hostil = muerte instantanea.
 *
 * Implementa {@link Perceivable} (lo que los sentidos consultan) y {@link Mortal}
 * (lo que el contacto letal necesita) — SOLID: DIP/ISP. Observa su propia muerte
 * mediante listeners (patron Observer) para que el CheckpointManager respawnee.
 */
public final class Player implements Perceivable, Mortal {

    private final Camera cam;                 // la vista en primera persona
    private final BetterCharacterControl body; // cuerpo fisico (gravedad + colision)
    private final StaminaComponent stamina = new StaminaComponent();
    private final SanityComponent sanity = new SanityComponent();

    private boolean alive = true;
    private boolean sprinting = false;
    private boolean holdingBreath = false;
    private boolean hidden = false;
    private boolean sheltered = false;

    private final List<Consumer<DeathCause>> diedListeners = new ArrayList<>();

    public Player(Camera cam, BetterCharacterControl body) {
        this.cam = cam;
        this.body = body;
    }

    public void update(float tpf) {
        stamina.update(tpf);
        if (sprinting && !stamina.canSprint()) {
            setSprinting(false);
        }
    }

    // ----- Estado de movimiento / sigilo -----

    public void setSprinting(boolean s) {
        this.sprinting = s;
        stamina.setSprinting(s);
    }

    public boolean isSprinting() {
        return sprinting;
    }

    public void setHoldingBreath(boolean b) {
        this.holdingBreath = b;
    }

    public boolean isHoldingBreath() {
        return holdingBreath;
    }

    public void setHidden(boolean b) {
        this.hidden = b;
    }

    public boolean isHidden() {
        return hidden;
    }

    public void setSheltered(boolean b) {
        this.sheltered = b;
    }

    public StaminaComponent getStamina() {
        return stamina;
    }

    public SanityComponent getSanity() {
        return sanity;
    }

    // ----- Perceivable -----

    @Override
    public Vector3f getPerceptionLocation() {
        return cam.getLocation().clone();
    }

    @Override
    public boolean isHiddenFromSight() {
        return hidden;
    }

    @Override
    public boolean isEmittingNoise() {
        // Hace ruido si corre y no se oculta ni contiene la respiracion.
        return sprinting && !holdingBreath && !hidden;
    }

    @Override
    public boolean isPerceivable() {
        return alive;
    }

    @Override
    public boolean isSheltered() {
        return sheltered;
    }

    // ----- Mortal -----

    @Override
    public void killInstantly(DeathCause cause) {
        if (!alive) {
            return; // idempotente
        }
        alive = false;
        for (Consumer<DeathCause> l : diedListeners) {
            l.accept(cause);
        }
    }

    @Override
    public boolean isAlive() {
        return alive;
    }

    /** Se suscribe al evento de muerte (Observer). */
    public void onDied(Consumer<DeathCause> listener) {
        diedListeners.add(listener);
    }

    /** Teletransporta el cuerpo fisico al checkpoint y revive (la camara lo sigue). */
    public void respawnAt(Vector3f location) {
        body.warp(location.clone());
        body.setWalkDirection(Vector3f.ZERO);
        alive = true;
        stamina.resetToFull();
        sanity.resetToFull();
    }
}
