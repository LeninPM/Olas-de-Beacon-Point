package com.olas.world;

import com.jme3.math.Vector3f;

/** Un punto de reaparicion. */
public final class Checkpoint {

    public final String id;
    public final Vector3f location;

    public Checkpoint(String id, Vector3f location) {
        this.id = id;
        this.location = location.clone();
    }
}
