package com.olas.world;

import com.jme3.math.Vector3f;
import com.olas.core.DeathCause;
import com.olas.player.Player;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Consumer;

/**
 * Respawn. Guarda el ultimo checkpoint y, al morir el jugador, lo reaparece.
 * Expone un hook (Observer) para el "audio fantasma" (eco de la muerte previa).
 */
public final class CheckpointManager {

    private Vector3f lastCheckpoint;
    private final List<Consumer<DeathCause>> respawnListeners = new ArrayList<>();

    public CheckpointManager(Vector3f initial) {
        this.lastCheckpoint = initial.clone();
    }

    public void setCheckpoint(Vector3f location) {
        this.lastCheckpoint = location.clone();
    }

    /** Suscrito al evento de muerte del jugador (Observer). */
    public void handlePlayerDied(Player player, DeathCause cause) {
        player.respawnAt(lastCheckpoint);
        for (Consumer<DeathCause> l : respawnListeners) {
            l.accept(cause); // hook: aqui se dispararia el audio fantasma
        }
    }

    public void onRespawn(Consumer<DeathCause> listener) {
        respawnListeners.add(listener);
    }
}
