package com.olas.audio;

import com.jme3.asset.AssetManager;
import com.jme3.audio.AudioData;
import com.jme3.audio.AudioNode;
import com.jme3.scene.Node;

/**
 * Audio del juego (SRP: solo carga y dispara sonidos). Es TOLERANTE a archivos
 * faltantes: si un .wav no esta en los recursos, ese sonido queda en null y sus
 * metodos son no-op (el juego nunca crashea por falta de audio). Asi la LOGICA del
 * audio esta completa y basta con dejar los .wav en src/main/resources/Sounds/ para
 * que suenen; los placeholders actuales se sustituiran por foley/librerias con licencia.
 *
 * Eventos:
 *  - ambiente: bucle de viento/atmosfera, siempre sonando.
 *  - latido: bucle que sube de volumen SOLO cuando algo te persigue (amenaza).
 *  - deteccion: "stinger" de una sola vez al pasar de a salvo a detectado.
 *  - muerte: golpe de una sola vez al morir.
 */
public final class SoundSystem {

    private static final float AMBIENT_VOLUME = 0.45f;
    private static final float HEARTBEAT_VOLUME = 0.7f;

    private final AssetManager assetManager;
    private final Node root;

    private AudioNode ambient;
    private AudioNode heartbeat;
    private AudioNode detection;
    private AudioNode death;

    public SoundSystem(AssetManager assetManager, Node root) {
        this.assetManager = assetManager;
        this.root = root;
        ambient = load("Sounds/ambient_wind.wav", true, AMBIENT_VOLUME);
        heartbeat = load("Sounds/heartbeat.wav", true, 0f); // arranca mudo; sube con amenaza
        detection = load("Sounds/detection.wav", false, 0.9f);
        death = load("Sounds/death.wav", false, 0.9f);
    }

    /** Carga un AudioNode de forma tolerante: si falla, devuelve null (no-op). */
    private AudioNode load(String path, boolean looping, float volume) {
        try {
            AudioNode n = new AudioNode(assetManager, path, AudioData.DataType.Buffer);
            n.setLooping(looping);
            n.setPositional(false); // audio no-espacial (ambiente/HUD)
            n.setVolume(volume);
            root.attachChild(n);
            return n;
        } catch (RuntimeException e) {
            System.out.println("[audio] no se pudo cargar " + path
                    + " (" + e.getMessage() + "); se omite ese sonido.");
            return null;
        }
    }

    /** Arranca los bucles (ambiente audible, latido mudo a la espera de amenaza). */
    public void startAmbient() {
        if (ambient != null) {
            ambient.play();
        }
        if (heartbeat != null) {
            heartbeat.setVolume(0f);
            heartbeat.play();
        }
    }

    /**
     * Fija el volumen del latido segun si hay amenaza. Idempotente: llamarlo con el
     * mismo valor cada frame no tiene efecto audible, y con false SIEMPRE lo silencia
     * (no depende de ningun estado previo, asi nunca queda un latido residual).
     */
    public void setThreatened(boolean t) {
        if (heartbeat != null) {
            heartbeat.setVolume(t ? HEARTBEAT_VOLUME : 0f);
        }
    }

    /** "Stinger" de una sola vez: te acaban de detectar. */
    public void playDetection() {
        if (detection != null) {
            detection.playInstance();
        }
    }

    /** Golpe de una sola vez: has muerto. */
    public void playDeath() {
        if (death != null) {
            death.playInstance();
        }
    }

    /** Detiene los bucles (al cerrar). */
    public void stopAll() {
        if (ambient != null) {
            ambient.stop();
        }
        if (heartbeat != null) {
            heartbeat.stop();
        }
    }
}
