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

    private int currentIndex = -1;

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

    public void startGame() {
        if (!waves.isEmpty()) {
            startWave(0);
        }
    }

    public void completeCurrentWave() {
        if (currentIndex + 1 < waves.size()) {
            startWave(currentIndex + 1);
        }
    }

    private void startWave(int index) {
        currentIndex = index;
        WaveDefinition def = waves.get(index);

        for (Creature c : creatures) {
            c.setActive(c.getWaveId() == def.waveId);
        }
        for (BiConsumer<Integer, String> l : waveStartedListeners) {
            l.accept(def.waveId, def.introCaption);
        }
    }

    public int currentWaveId() {
        return currentIndex >= 0 ? waves.get(currentIndex).waveId : -1;
    }
}
