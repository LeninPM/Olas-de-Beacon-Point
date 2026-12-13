package com.olas.wave;

import com.olas.creatures.Creature;

import java.util.ArrayList;
import java.util.List;
import java.util.function.BiConsumer;

/**
 * Progresion de olas, data-driven. Activa las criaturas cuyo waveId coincide con
 * la ola actual y desactiva el resto. Emite eventos (Observer) para que el HUD u
 * otros sistemas reaccionen sin acoplarse.
 */
public final class WaveManager {

    private final List<WaveDefinition> waves = new ArrayList<>();
    private final List<Creature> creatures = new ArrayList<>();
    private final List<BiConsumer<Integer, String>> waveStartedListeners = new ArrayList<>();
    private final List<Runnable> allCompletedListeners = new ArrayList<>();

    private int currentIndex = -1;
    private float elapsed = 0f;
    private boolean finished = false;

    public void setWaves(List<WaveDefinition> newWaves) {
        waves.clear();
        waves.addAll(newWaves);
    }

    public void registerCreature(Creature c) {
        creatures.add(c);
    }

    public void onWaveStarted(BiConsumer<Integer, String> listener) {
        waveStartedListeners.add(listener);
    }

    public void onAllWavesCompleted(Runnable listener) {
        allCompletedListeners.add(listener);
    }

    public void startGame() {
        if (!waves.isEmpty()) {
            startWave(0);
        }
    }

    /** Reinicia la progresion a la primera ola (para volver a jugar tras ganar/perder). */
    public void restart() {
        currentIndex = -1;
        elapsed = 0f;
        finished = false;
        startGame();
    }

    public boolean isFinished() {
        return finished;
    }

    /** Avanza el temporizador de auto-avance. Llamar cada frame desde el bucle. */
    public void update(float tpf) {
        if (currentIndex < 0 || finished) {
            return;
        }
        WaveDefinition def = waves.get(currentIndex);
        if (def.autoAdvanceSeconds > 0f) {
            elapsed += tpf;
            if (elapsed >= def.autoAdvanceSeconds) {
                completeCurrentWave();
            }
        }
    }

    public void completeCurrentWave() {
        if (finished || currentIndex < 0) {
            return;
        }
        if (currentIndex + 1 < waves.size()) {
            startWave(currentIndex + 1);
        } else {
            finished = true;
            for (Runnable r : allCompletedListeners) {
                r.run();
            }
        }
    }

    private void startWave(int index) {
        currentIndex = index;
        elapsed = 0f;
        WaveDefinition def = waves.get(index);

        for (Creature c : creatures) {
            c.setActive(c.getWaveId() == def.waveId);
        }
        for (BiConsumer<Integer, String> l : waveStartedListeners) {
            l.accept(def.waveId, def.introCaption);
        }
    }

    public int currentWaveId() {
        return (currentIndex >= 0 && currentIndex < waves.size()) ? waves.get(currentIndex).waveId : -1;
    }
}
