package com.olas.narrative;

import java.util.ArrayDeque;
import java.util.Deque;

/**
 * Radio de Alan Graves (SRP: solo gestiona la cola de mensajes narrativos).
 * Los mensajes se encolan (p. ej. al empezar cada ola) y se reproducen de uno en
 * uno, cada {@link #MESSAGE_SECONDS} segundos. El HUD solo pregunta el mensaje actual.
 */
public final class RadioSystem {

    private static final float MESSAGE_SECONDS = 5f;

    private final Deque<String> queue = new ArrayDeque<>();
    private String current = "";
    private boolean playing = false; // estado explicito (no depende de que el texto sea vacio)
    private float timer = 0f;

    public void enqueue(String line) {
        if (line == null || line.isEmpty()) {
            return; // ignora lineas nulas/vacias (ArrayDeque no admite null)
        }
        queue.addLast(line);
    }

    /** Avanza la reproduccion. Llamar cada frame mientras se juega. */
    public void update(float tpf) {
        if (playing) {
            timer -= tpf;
            if (timer <= 0f) {
                playing = false;
                current = "";
            }
        }
        if (!playing && !queue.isEmpty()) {
            current = queue.pollFirst();
            playing = true;
            timer = MESSAGE_SECONDS;
        }
    }

    public boolean hasMessage() {
        return playing;
    }

    public String current() {
        return current;
    }

    /** Vacia todo (al reiniciar la partida). */
    public void clear() {
        queue.clear();
        current = "";
        playing = false;
        timer = 0f;
    }
}
