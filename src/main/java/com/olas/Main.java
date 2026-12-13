package com.olas;

import com.jme3.app.SimpleApplication;
import com.jme3.font.BitmapFont;
import com.jme3.font.BitmapText;
import com.jme3.input.KeyInput;
import com.jme3.input.controls.ActionListener;
import com.jme3.input.controls.KeyTrigger;
import com.jme3.light.AmbientLight;
import com.jme3.light.DirectionalLight;
import com.jme3.material.Material;
import com.jme3.math.ColorRGBA;
import com.jme3.math.Vector3f;
import com.jme3.scene.Geometry;
import com.jme3.scene.shape.Box;
import com.jme3.system.AppSettings;

import com.olas.core.CreatureState;
import com.olas.core.DeathCause;
import com.olas.creatures.Creature;
import com.olas.creatures.TestDummy;
import com.olas.player.Player;
import com.olas.wave.WaveDefinition;
import com.olas.wave.WaveManager;
import com.olas.world.CheckpointManager;

import java.util.ArrayList;
import java.util.List;

/**
 * COMPOSITION ROOT (como el GameMode en la version UE5): un unico sitio construye
 * y CABLEA todo el juego. Arranca en una escena vacia por codigo: suelo, luces,
 * jugador, criatura de prueba, olas y checkpoint. Sin assets ni editor.
 */
public final class Main extends SimpleApplication {

    private static final float WALK_SPEED = 12f;
    private static final float SPRINT_SPEED = 22f;

    private Player player;
    private WaveManager waveManager;
    private CheckpointManager checkpointManager;
    private final List<Creature> creatures = new ArrayList<>();

    private BitmapText hud;
    private String banner = "";
    private float bannerTimer = 0f;

    private boolean sprintHeld = false;
    private final Vector3f lastCamPos = new Vector3f();

    public static void main(String[] args) {
        Main app = new Main();
        AppSettings settings = new AppSettings(true);
        settings.setTitle("Olas de Beacon Point - Fase 1 (Java/jME)");
        settings.setResolution(1280, 720);
        app.setSettings(settings);
        app.setShowSettings(false); // sin el dialogo de arranque de jME
        app.start();
    }

    @Override
    public void simpleInitApp() {
        buildEnvironment();

        Vector3f startPos = new Vector3f(0f, 1.8f, 12f);
        cam.setLocation(startPos);
        cam.lookAt(new Vector3f(0f, 1.5f, 0f), Vector3f.UNIT_Y);
        lastCamPos.set(startPos);

        // --- Jugador ---
        player = new Player(cam);

        // --- Respawn + Observer (muerte -> checkpoint) ---
        checkpointManager = new CheckpointManager(startPos);
        checkpointManager.setCheckpoint(startPos);
        player.onDied(cause -> {
            checkpointManager.handlePlayerDied(player, cause);
            showBanner("Has muerto (" + cause + "). Respawn en el checkpoint.");
        });

        // --- Criatura de prueba (hostil, Wave 0) ---
        TestDummy dummy = new TestDummy("test_dummy");
        dummy.setPosition(new Vector3f(0f, 1f, -3f));
        dummy.faceToward(startPos);
        attachCreatureVisual(dummy, ColorRGBA.Red);
        creatures.add(dummy);

        // --- Olas por codigo (data-driven en memoria) ---
        waveManager = new WaveManager();
        List<WaveDefinition> waves = new ArrayList<>();
        waves.add(new WaveDefinition(0, "Wave 0 - Prueba", "Algo se mueve en Beacon Point..."));
        waveManager.setWaves(waves);
        for (Creature c : creatures) {
            waveManager.registerCreature(c);
        }
        waveManager.onWaveStarted((id, intro) -> showBanner("Ola " + id + ": " + intro));
        waveManager.startGame();

        setupInput();
        setupHud();

        flyCam.setMoveSpeed(WALK_SPEED);
        flyCam.setDragToRotate(false);
    }

    // ---------------------------------------------------------------- Escena ----

    private void buildEnvironment() {
        viewPort.setBackgroundColor(new ColorRGBA(0.02f, 0.02f, 0.04f, 1f)); // noche

        // Suelo (cubo aplanado)
        Geometry floor = new Geometry("Floor", new Box(50f, 0.1f, 50f));
        floor.setMaterial(litMaterial(new ColorRGBA(0.15f, 0.15f, 0.17f, 1f)));
        floor.setLocalTranslation(0f, -0.1f, 0f);
        rootNode.attachChild(floor);

        // Cajas de referencia
        addBox(new Vector3f(6f, 1f, -2f), new Vector3f(1f, 1f, 1f), ColorRGBA.DarkGray);
        addBox(new Vector3f(-7f, 2f, 3f), new Vector3f(1f, 2f, 1f), ColorRGBA.DarkGray);

        // Luces
        DirectionalLight sun = new DirectionalLight();
        sun.setDirection(new Vector3f(-0.5f, -0.9f, -0.4f).normalizeLocal());
        sun.setColor(ColorRGBA.White.mult(0.6f));
        rootNode.addLight(sun);

        AmbientLight ambient = new AmbientLight();
        ambient.setColor(ColorRGBA.White.mult(0.25f));
        rootNode.addLight(ambient);
    }

    private Material litMaterial(ColorRGBA color) {
        Material mat = new Material(assetManager, "Common/MatDefs/Light/Lighting.j3md");
        mat.setBoolean("UseMaterialColors", true);
        mat.setColor("Diffuse", color);
        mat.setColor("Ambient", color.mult(1.2f));
        mat.setColor("Specular", ColorRGBA.White);
        mat.setFloat("Shininess", 12f);
        return mat;
    }

    private void addBox(Vector3f pos, Vector3f halfExtents, ColorRGBA color) {
        Geometry g = new Geometry("Box", new Box(halfExtents.x, halfExtents.y, halfExtents.z));
        g.setMaterial(litMaterial(color));
        g.setLocalTranslation(pos);
        rootNode.attachChild(g);
    }

    private void attachCreatureVisual(Creature c, ColorRGBA color) {
        Geometry g = new Geometry("Creature_" + c.getId(), new Box(0.6f, 1f, 0.6f));
        g.setMaterial(litMaterial(color));
        g.setLocalTranslation(c.getPosition());
        rootNode.attachChild(g);
        c.setSpatial(g);
    }

    // ----------------------------------------------------------------- Input ----

    private void setupInput() {
        inputManager.addMapping("Sprint", new KeyTrigger(KeyInput.KEY_LSHIFT));
        inputManager.addMapping("HoldBreath", new KeyTrigger(KeyInput.KEY_C));
        inputManager.addMapping("Crouch", new KeyTrigger(KeyInput.KEY_LCONTROL));
        inputManager.addMapping("Interact", new KeyTrigger(KeyInput.KEY_E));

        ActionListener listener = (name, pressed, tpf) -> {
            switch (name) {
                case "Sprint" -> sprintHeld = pressed;
                case "HoldBreath" -> player.setHoldingBreath(pressed);
                case "Crouch" -> player.setHidden(pressed);
                case "Interact" -> {
                    if (pressed) {
                        showBanner("Interactuar (stub)");
                    }
                }
                default -> { }
            }
        };
        inputManager.addListener(listener, "Sprint", "HoldBreath", "Crouch", "Interact");
    }

    private void setupHud() {
        BitmapFont font = assetManager.loadFont("Interface/Fonts/Default.fnt");
        hud = new BitmapText(font);
        hud.setSize(font.getCharSet().getRenderedSize());
        hud.setColor(ColorRGBA.White);
        hud.setLocalTranslation(10f, cam.getHeight() - 10f, 0f);
        guiNode.attachChild(hud);
    }

    // ------------------------------------------------------------- Bucle ---------

    @Override
    public void simpleUpdate(float tpf) {
        if (player == null) {
            return;
        }

        // Gasta stamina solo si realmente se mueve corriendo.
        Vector3f pos = cam.getLocation();
        boolean moving = pos.distance(lastCamPos) > 0.0001f;
        lastCamPos.set(pos);

        boolean sprinting = sprintHeld && moving && player.getStamina().canSprint();
        player.setSprinting(sprinting);
        flyCam.setMoveSpeed(sprinting ? SPRINT_SPEED : WALK_SPEED);
        player.update(tpf);

        // Criaturas: deteccion (Strategy) + contacto letal (interfaz Mortal).
        boolean threatened = false;
        for (Creature c : creatures) {
            if (!c.isActive()) {
                continue;
            }
            c.update(tpf);
            if (c.sensesTarget(player)) {
                c.setState(CreatureState.CHASING);
                threatened = true;
            } else if (c.getState() == CreatureState.CHASING) {
                c.setState(CreatureState.SEARCHING);
            }
            if (c.isHostile() && player.isAlive() && c.isContacting(player.getPerceptionLocation())) {
                player.killInstantly(DeathCause.CREATURE_CONTACT);
            }
        }

        // Cordura: baja bajo amenaza, se recupera a salvo.
        if (threatened) {
            player.getSanity().drain(tpf);
        } else {
            player.getSanity().regen(tpf);
        }

        updateHud(threatened);

        if (bannerTimer > 0f) {
            bannerTimer -= tpf;
            if (bannerTimer <= 0f) {
                banner = "";
            }
        }
    }

    private void updateHud(boolean threatened) {
        String text = "OLAS DE BEACON POINT - Fase 1 (Java/jME)\n"
                + "Vida: " + (player.isAlive() ? "VIVO" : "MUERTO") + "\n"
                + "Stamina: " + pct(player.getStamina().normalized())
                + (player.getStamina().isExhausted() ? " (agotado)" : (player.isSprinting() ? " (corriendo)" : "")) + "\n"
                + "Cordura: " + pct(player.getSanity().normalized())
                + (threatened ? " (amenaza cerca)" : "") + "\n"
                + "Sigilo: " + (player.isHidden() ? "ESCONDIDO" : "visible")
                + "   Respiracion: " + (player.isHoldingBreath() ? "contenida" : "normal") + "\n"
                + "Ola actual: " + waveManager.currentWaveId() + "\n"
                + "WASD mover - Shift correr - Ctrl esconderse - C respiracion - E interactuar\n"
                + (banner.isEmpty() ? "" : "\n>> " + banner);
        hud.setText(text);
    }

    private static String pct(float normalized) {
        return Math.round(normalized * 100f) + "%";
    }

    private void showBanner(String message) {
        banner = message;
        bannerTimer = 3f;
    }
}
