package com.olas.core;

/**
 * Estado global de la partida (SRP: solo decide ganar/perder y cuenta muertes).
 *
 * El juego no se "gana" matando: se sobrevive a todas las olas. Pero morir tiene
 * coste: cada muerte consume "voluntad"; agotarla = GAME OVER (el loop de muertes
 * de la narrativa tiene un limite psicologico).
 */
public final class GameDirector {

    public enum State { PLAYING, WON, LOST }

    /** Los 3 finales (se elige segun como jugaste al llegar al faro). */
    public enum Ending { NONE, FALSE_ESCAPE, ALANS_TRUTH, THE_LOOP }

    private State state = State.PLAYING;
    private Ending ending = Ending.NONE;
    private int deaths = 0;
    private final int maxDeaths;

    public GameDirector(int maxDeaths) {
        this.maxDeaths = maxDeaths;
    }

    public State getState() {
        return state;
    }

    public boolean isPlaying() {
        return state == State.PLAYING;
    }

    public int getDeaths() {
        return deaths;
    }

    public int getMaxDeaths() {
        return maxDeaths;
    }

    /** Registra una muerte; si se agota la voluntad, se pierde. */
    public void registerDeath() {
        if (state != State.PLAYING) {
            return;
        }
        deaths++;
        if (deaths >= maxDeaths) {
            state = State.LOST;
        }
    }

    /** Sobreviviste todas las olas (sin final concreto; p. ej. atajo de prueba). */
    public void win() {
        if (state == State.PLAYING) {
            state = State.WON;
        }
    }

    /** Llegaste al faro: ganas con uno de los 3 finales (NONE/null no es valido). */
    public void winWithEnding(Ending e) {
        if (state == State.PLAYING && e != null && e != Ending.NONE) {
            state = State.WON;
            ending = e;
        }
    }

    public Ending getEnding() {
        return ending;
    }

    public void reset() {
        state = State.PLAYING;
        ending = Ending.NONE;
        deaths = 0;
    }
}
