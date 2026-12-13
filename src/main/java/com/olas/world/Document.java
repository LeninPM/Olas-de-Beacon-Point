package com.olas.world;

import com.jme3.math.Vector3f;

/**
 * Nota de lore coleccionable en el mundo. El jugador la lee con [E] si esta cerca.
 * Solo datos: posicion, radio de interaccion, titulo, cuerpo y si ya se leyo.
 */
public final class Document {

    private final String id;
    private final String title;
    private final String body;
    private final Vector3f position;
    private final float radius;
    private boolean read = false;

    public Document(String id, String title, String body, Vector3f position, float radius) {
        this.id = id;
        this.title = title;
        this.body = body;
        this.position = position.clone();
        this.radius = radius;
    }

    public String getId() {
        return id;
    }

    public String getTitle() {
        return title;
    }

    public String getBody() {
        return body;
    }

    public Vector3f getPosition() {
        return position.clone();
    }

    /** True si el punto dado esta dentro del radio de interaccion (plano XZ). */
    public boolean isNear(Vector3f p) {
        float dx = position.x - p.x;
        float dz = position.z - p.z;
        return (dx * dx + dz * dz) <= radius * radius;
    }

    public boolean isRead() {
        return read;
    }

    public void markRead() {
        read = true;
    }

    /** Vuelve a marcarla como no leida (para reiniciar la partida). */
    public void resetRead() {
        read = false;
    }
}
