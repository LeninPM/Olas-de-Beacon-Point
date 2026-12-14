package com.olas;

import com.jme3.app.SimpleApplication;
import com.jme3.bullet.BulletAppState;
import com.jme3.bullet.control.BetterCharacterControl;
import com.jme3.bullet.control.RigidBodyControl;
import com.jme3.collision.CollisionResults;
import com.jme3.font.BitmapFont;
import com.jme3.font.BitmapText;
import com.jme3.input.KeyInput;
import com.jme3.input.controls.ActionListener;
import com.jme3.input.controls.KeyTrigger;
import com.jme3.light.AmbientLight;
import com.jme3.light.DirectionalLight;
import com.jme3.light.PointLight;
import com.jme3.light.SpotLight;
import com.jme3.material.Material;
import com.jme3.math.ColorRGBA;
import com.jme3.math.FastMath;
import com.jme3.math.Ray;
import com.jme3.math.Vector3f;
import com.jme3.post.FilterPostProcessor;
import com.jme3.post.filters.FogFilter;
import com.jme3.scene.Geometry;
import com.jme3.scene.Node;
import com.jme3.scene.Spatial;
import com.jme3.scene.shape.Box;
import com.jme3.system.AppSettings;

import com.olas.core.CreatureState;
import com.olas.core.DeathCause;
import com.olas.core.GameDirector;
import com.olas.audio.SoundSystem;
import com.olas.creatures.Creature;
import com.olas.creatures.CreatureVisuals;
import com.olas.creatures.Creature_BigCharlie;
import com.olas.creatures.Creature_BridgeWorm;
import com.olas.creatures.Creature_CartoonCat;
import com.olas.creatures.Creature_Fugitive;
import com.olas.creatures.Creature_GodOfBirds;
import com.olas.creatures.Creature_LongHorse;
import com.olas.creatures.Creature_SirenHead;
import com.olas.creatures.Creature_StickerFace;
import com.olas.creatures.Creature_TheRake;
import com.olas.creatures.Creature_Watcher;
import com.olas.creatures.senses.LineOfSightChecker;
import com.olas.narrative.RadioSystem;
import com.olas.player.Player;
import com.olas.wave.WaveDefinition;
import com.olas.wave.WaveManager;
import com.olas.world.CheckpointManager;
import com.olas.world.Document;

import java.util.ArrayList;
import java.util.List;

/**
 * COMPOSITION ROOT (como el GameMode en la version UE5): un unico sitio construye
 * y CABLEA todo el juego. Arranca en una escena vacia por codigo: suelo + cajas
 * SOLIDOS (fisica jBullet), jugador con gravedad/colision, criatura de prueba,
 * olas y checkpoint. Sin assets ni editor.
 */
public final class Main extends SimpleApplication {

    private static final float WALK_SPEED = 6f;    // m/s caminando
    private static final float SPRINT_SPEED = 11f;  // m/s corriendo
    private static final float EYE_HEIGHT = 1.6f;   // altura de la camara sobre los pies
    private static final float DUCK_EYE = 0.9f;     // altura agachado
    private static final float FATAL_FALL = 6f;     // caer mas de 6 m = muerte
    private static final float VOID_Y = -10f;       // caer bajo esto (al vacio) = muerte

    // Refugio (bajo techo): zona segura frente a criaturas aereas (God of Birds).
    private static final float SHELTER_MIN_X = -14f, SHELTER_MAX_X = -6f;
    private static final float SHELTER_MIN_Z = -2f, SHELTER_MAX_Z = 6f;

    // Faro (objetivo final de la Ola 4): llegar aqui dispara el final.
    private static final float GOAL_MIN_X = -23f, GOAL_MAX_X = -17f;
    private static final float GOAL_MIN_Z = -23f, GOAL_MAX_Z = -17f;

    private BulletAppState bulletAppState;
    private Node obstacles;            // geometria que bloquea la vista (suelo, paredes, cajas)
    private LineOfSightChecker losChecker;
    private SpotLight flashlight;      // linterna que sigue a la camara
    private boolean flashlightOn = true;
    private final ColorRGBA flashlightColor = new ColorRGBA(1f, 0.97f, 0.85f, 1f); // luz calida
    private Node playerNode;
    private BetterCharacterControl playerBody;

    private Player player;
    private WaveManager waveManager;
    private CheckpointManager checkpointManager;
    private GameDirector director;
    private RadioSystem radio;
    private SoundSystem sound;          // audio (ambiente, latido, stingers)
    private boolean wasThreatened = false; // para disparar el stinger al ser detectado
    private CreatureVisuals visuals;   // builder de siluetas (greybox)
    private final List<Creature> creatures = new ArrayList<>();

    private final List<Document> documents = new ArrayList<>();
    private Document readingDoc;   // nota que se esta leyendo ahora (o null)
    private float readingTimer = 0f;
    private Document nearbyDoc;    // nota al alcance para pulsar [E] (o null)

    private BitmapText hud;
    private String banner = "";
    private float bannerTimer = 0f;

    // Estado de input
    private boolean moveForward, moveBackward, moveLeft, moveRight;
    private boolean sprintHeld;

    // Seguimiento de caida (para muerte por caida)
    private boolean wasAirborne = false;
    private float fallApexY = 0f;

    private final Vector3f startPos = new Vector3f(0f, 0f, 12f);     // pies en el suelo
    private final Vector3f escapeStart = new Vector3f(4f, 0f, 8f);   // arranque de la Ola 4 (losa A)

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
        // --- Fisica ---
        bulletAppState = new BulletAppState();
        stateManager.attach(bulletAppState);
        // bulletAppState.setDebugEnabled(true); // descomenta para ver las formas de colision

        // Nodo con todo lo que bloquea la vista (suelo, paredes, cajas).
        obstacles = new Node("Obstacles");
        rootNode.attachChild(obstacles);
        buildEnvironment();

        // Linea de vision del mundo: lanza un rayo contra los obstaculos.
        // Se inyecta en los sentidos de Vista (DIP): el sentido no conoce la escena.
        losChecker = (from, to) -> {
            Vector3f diff = to.subtract(from);
            float dist = diff.length();
            if (dist < 0.01f) {
                return true;
            }
            Ray ray = new Ray(from, diff.normalizeLocal());
            ray.setLimit(dist - 0.5f); // justo antes del objetivo
            CollisionResults results = new CollisionResults();
            obstacles.collideWith(ray, results);
            return results.size() == 0; // nada en medio = hay linea de vision
        };

        // --- Jugador: capsula fisica con gravedad ---
        playerNode = new Node("Player");
        playerBody = new BetterCharacterControl(0.4f, 1.8f, 80f);
        playerBody.setGravity(new Vector3f(0f, -30f, 0f));
        playerNode.addControl(playerBody);
        rootNode.attachChild(playerNode);
        bulletAppState.getPhysicsSpace().add(playerBody);
        playerBody.warp(startPos);

        player = new Player(cam, playerBody);
        cam.setLocation(startPos.add(0f, EYE_HEIGHT, 0f));
        cam.lookAt(new Vector3f(0f, 1.2f, 0f), Vector3f.UNIT_Y);

        // --- Respawn + Observer (muerte -> checkpoint) ---
        checkpointManager = new CheckpointManager(startPos);
        checkpointManager.setCheckpoint(startPos);

        // Director de juego: cada muerte consume voluntad; agotarla = GAME OVER.
        director = new GameDirector(5);
        radio = new RadioSystem(); // voz de Alan Graves

        player.onDied(cause -> {
            if (sound != null) {
                sound.playDeath();
                sound.setThreatened(false); // corta el latido al morir
            }
            wasThreatened = false; // re-arma el stinger: si te reencuentran, vuelve a sonar
            director.registerDeath();
            checkpointManager.handlePlayerDied(player, cause);
            // Reinicia el seguimiento de caida tras teletransportar al checkpoint.
            wasAirborne = false;
            fallApexY = startPos.y;
            if (director.isPlaying()) {
                int left = director.getMaxDeaths() - director.getDeaths();
                showBanner("Has muerto (" + cause + "). Te queda voluntad para " + left + " muertes mas.");
                radio.enqueue("...¿sigues ahi? Levantate. No pares.");
            }
        });

        // Builder de siluetas (usa la misma fabrica de materiales litMaterial).
        visuals = new CreatureVisuals(this::litMaterial);

        // Nota: las criaturas se colocan con y=0 (PIES en el suelo). Las siluetas se
        // construyen de pie desde y=0 local. El gameplay (persecucion/contacto/sentidos)
        // vive en el plano XZ, que no cambia respecto a antes.

        // --- Ola 0: criaturas BENEVOLAS (presagio, NO matan) ---
        ColorRGBA longHorseColor = new ColorRGBA(0.75f, 0.72f, 0.65f, 1f); // hueso palido
        ColorRGBA charlieColor = new ColorRGBA(0.45f, 0.40f, 0.35f, 1f);   // marron apagado

        Creature_LongHorse longHorse = new Creature_LongHorse("long_horse");
        longHorse.setPosition(new Vector3f(0f, 0f, -18f));
        longHorse.faceToward(startPos);
        attachCreatureVisual(longHorse, visuals.longHorse(longHorseColor));
        creatures.add(longHorse);

        Creature_BigCharlie bigCharlie = new Creature_BigCharlie("big_charlie");
        bigCharlie.setPosition(new Vector3f(-16f, 0f, -10f));
        bigCharlie.faceToward(startPos);
        attachCreatureVisual(bigCharlie, visuals.bigCharlie(charlieColor));
        creatures.add(bigCharlie);

        // --- Ola 1: "The Scouts" (varias criaturas) ---
        ColorRGBA stickerColor = ColorRGBA.Orange;
        ColorRGBA watcherColor = new ColorRGBA(0.6f, 0.1f, 0.8f, 1f); // morado

        Creature_StickerFace sticker1 = new Creature_StickerFace("sticker_1");
        sticker1.setPosition(new Vector3f(-6f, 0f, -8f));
        attachCreatureVisual(sticker1, visuals.stickerFace(stickerColor));
        creatures.add(sticker1);

        Creature_StickerFace sticker2 = new Creature_StickerFace("sticker_2");
        sticker2.setPosition(new Vector3f(3f, 0f, -10f));
        attachCreatureVisual(sticker2, visuals.stickerFace(stickerColor));
        creatures.add(sticker2);

        Creature_Watcher watcher = new Creature_Watcher("watcher_1");
        watcher.setPosition(new Vector3f(-12f, 0f, -14f));
        attachCreatureVisual(watcher, visuals.watcher(watcherColor));
        creatures.add(watcher);

        // --- Ola 2: "El Colapso" (aerea + implacable) ---
        ColorRGBA birdColor = new ColorRGBA(0.08f, 0.08f, 0.12f, 1f); // negro-cuervo
        ColorRGBA fugitiveColor = new ColorRGBA(0.5f, 0.0f, 0.0f, 1f); // rojo sangre oscuro

        Creature_GodOfBirds birds = new Creature_GodOfBirds("god_of_birds");
        birds.setPosition(new Vector3f(10f, 0f, -16f)); // la silueta flota (alas en el aire)
        attachCreatureVisual(birds, visuals.godOfBirds(birdColor));
        creatures.add(birds);

        Creature_Fugitive fugitive = new Creature_Fugitive("the_fugitive");
        fugitive.setPosition(new Vector3f(18f, 0f, 16f));
        attachCreatureVisual(fugitive, visuals.fugitive(fugitiveColor));
        creatures.add(fugitive);

        // --- Ola 3: "El Desgarre" (emboscada + sonido) ---
        ColorRGBA wormColor = new ColorRGBA(0.55f, 0.55f, 0.20f, 1f);  // gris-amarillo enfermo
        ColorRGBA sirenColor = new ColorRGBA(0.30f, 0.30f, 0.33f, 1f); // metal oxidado

        Creature_BridgeWorm worm = new Creature_BridgeWorm("bridge_worm");
        worm.setPosition(new Vector3f(17f, 0f, 0f)); // embosca en la losa B (el cruce)
        attachCreatureVisual(worm, visuals.bridgeWorm(wormColor));
        creatures.add(worm);

        Creature_SirenHead siren = new Creature_SirenHead("siren_head");
        siren.setPosition(new Vector3f(-18f, 0f, -18f));
        siren.faceToward(startPos);
        attachCreatureVisual(siren, visuals.sirenHead(sirenColor));
        creatures.add(siren);

        // --- Ola 4: "Lo que no se puede probar" (escape final al faro) ---
        ColorRGBA catColor = new ColorRGBA(0.95f, 0.95f, 0.98f, 1f);  // blanco-cartoon
        ColorRGBA rakeColor = new ColorRGBA(0.6f, 0.6f, 0.58f, 1f);   // gris palido

        // Cartoon Cat arranca en la esquina OPUESTA al faro (te da margen para correr).
        Creature_CartoonCat cat = new Creature_CartoonCat("cartoon_cat");
        cat.setPosition(new Vector3f(22f, 0f, 22f));
        attachCreatureVisual(cat, visuals.cartoonCat(catColor));
        creatures.add(cat);

        Creature_TheRake rake = new Creature_TheRake("the_rake");
        rake.setPosition(new Vector3f(16f, 0f, -16f));
        attachCreatureVisual(rake, visuals.theRake(rakeColor));
        creatures.add(rake);

        // Inyecta la linea de vision del mundo en los sentidos de todas las criaturas.
        for (Creature c : creatures) {
            c.injectLineOfSight(losChecker);
        }

        // --- Olas por codigo (data-driven en memoria) ---
        waveManager = new WaveManager();
        List<WaveDefinition> waves = new ArrayList<>();
        waves.add(new WaveDefinition(0, "Ola 0 - Los que observan",
                "Long Horse y Big Charlie NO atacan: te observan. Algo peor viene. (avanza sola en 12 s)", 12f));
        waves.add(new WaveDefinition(1, "Ola 1 - Exploradores",
                "Sticker Face (naranja, lento) y The Watcher (morado, te caza si te ve). Sobrevive 45 s.", 45f));
        waves.add(new WaveDefinition(2, "Ola 2 - El Colapso",
                "God of Birds (negro, aereo: metete BAJO TECHO) y The Fugitive (rojo: te huele, pon distancia). Sobrevive 50 s.", 50f));
        waves.add(new WaveDefinition(3, "Ola 3 - El Desgarre",
                "Bridge Worm (amarillo: NO te acerques a su zona) y Siren Head (metal: te OYE, no corras). Sobrevive 55 s.", 55f));
        waves.add(new WaveDefinition(4, "Ola 4 - Lo que no se puede probar",
                "Cartoon Cat (blanco) te ve SIEMPRE y es imparable. No luches: CORRE AL FARO (la torre brillante)."));
        waveManager.setWaves(waves);
        for (Creature c : creatures) {
            waveManager.registerCreature(c);
        }
        waveManager.onWaveStarted((id, intro) -> {
            showBanner("Ola " + id + ": " + intro);
            enqueueRadioFor(id);
            if (id == 4) {
                // Empieza el escape: te situa en un punto fijo, lejos del gato y con
                // el faro a tiro. Recarga la stamina (adrenalina) para que puedas
                // esprintar TODO el recorrido -> la carrera final es siempre ganable:
                // ~36.9 m al faro = 3.35 s a sprint 11; presupuesto de sprint ~5 s.
                playerBody.warp(escapeStart);
                playerBody.setWalkDirection(Vector3f.ZERO);
                player.getStamina().resetToFull();
                wasAirborne = false;
                fallApexY = escapeStart.y;
            }
        });
        waveManager.onAllWavesCompleted(() -> director.win()); // sobreviviste todas las olas
        waveManager.startGame();

        buildDocuments();
        setupAtmosphere();
        setupAudio();
        setupInput();
        setupHud();

        // flyCam SOLO para mirar con el raton; el movimiento lo maneja la fisica.
        flyCam.setMoveSpeed(0f);
        flyCam.setDragToRotate(false);
    }

    // ---------------------------------------------------------------- Escena ----

    private void buildEnvironment() {
        viewPort.setBackgroundColor(new ColorRGBA(0.02f, 0.02f, 0.04f, 1f)); // noche

        ColorRGBA floorColor = new ColorRGBA(0.15f, 0.15f, 0.17f, 1f);
        ColorRGBA wallColor = new ColorRGBA(0.10f, 0.10f, 0.13f, 1f);

        // Suelo en DOS losas con un hueco (trinchera) en x entre +5 y +9: caer ahi = muerte.
        addBox(new Vector3f(-10f, -0.25f, 0f), new Vector3f(15f, 0.25f, 25f), floorColor); // losa A: x[-25,5]
        addBox(new Vector3f(17f, -0.25f, 0f), new Vector3f(8f, 0.25f, 25f), floorColor);   // losa B: x[9,25]

        // Paredes perimetrales (limites del mapa: no te caes por los bordes exteriores).
        addBox(new Vector3f(-25f, 1.5f, 0f), new Vector3f(0.5f, 1.5f, 25f), wallColor); // oeste
        addBox(new Vector3f(25f, 1.5f, 0f), new Vector3f(0.5f, 1.5f, 25f), wallColor);  // este
        addBox(new Vector3f(0f, 1.5f, -25f), new Vector3f(25f, 1.5f, 0.5f), wallColor); // norte
        addBox(new Vector3f(0f, 1.5f, 25f), new Vector3f(25f, 1.5f, 0.5f), wallColor);  // sur

        // Cajas de cobertura (zona segura, losa A): sirven para romper linea de vision.
        addBox(new Vector3f(-4f, 1f, 0f), new Vector3f(1f, 1f, 1f), ColorRGBA.DarkGray);
        addBox(new Vector3f(-10f, 1.5f, 6f), new Vector3f(1f, 1.5f, 1f), ColorRGBA.DarkGray);

        // REFUGIO: un techo elevado bajo el que meterte para esconderte del cielo
        // (God of Birds). Centrado en la zona [-14,-6] x [-2,6], a 3.6 m de altura.
        float cx = (SHELTER_MIN_X + SHELTER_MAX_X) * 0.5f;
        float cz = (SHELTER_MIN_Z + SHELTER_MAX_Z) * 0.5f;
        float hx = (SHELTER_MAX_X - SHELTER_MIN_X) * 0.5f;
        float hz = (SHELTER_MAX_Z - SHELTER_MIN_Z) * 0.5f;
        addBox(new Vector3f(cx, 3.6f, cz), new Vector3f(hx, 0.2f, hz),
                new ColorRGBA(0.20f, 0.14f, 0.10f, 1f)); // techo (marron)
        // Pilares (solo visuales/colision en las esquinas del techo).
        addBox(new Vector3f(SHELTER_MIN_X, 1.7f, SHELTER_MIN_Z), new Vector3f(0.2f, 1.7f, 0.2f), ColorRGBA.Gray);
        addBox(new Vector3f(SHELTER_MAX_X, 1.7f, SHELTER_MIN_Z), new Vector3f(0.2f, 1.7f, 0.2f), ColorRGBA.Gray);
        addBox(new Vector3f(SHELTER_MIN_X, 1.7f, SHELTER_MAX_Z), new Vector3f(0.2f, 1.7f, 0.2f), ColorRGBA.Gray);
        addBox(new Vector3f(SHELTER_MAX_X, 1.7f, SHELTER_MAX_Z), new Vector3f(0.2f, 1.7f, 0.2f), ColorRGBA.Gray);

        // FARO (objetivo final): torre alta y brillante en la esquina noroeste.
        float gx = (GOAL_MIN_X + GOAL_MAX_X) * 0.5f;
        float gz = (GOAL_MIN_Z + GOAL_MAX_Z) * 0.5f;
        addBox(new Vector3f(gx, 4f, gz), new Vector3f(1.5f, 4f, 1.5f),
                new ColorRGBA(0.85f, 0.85f, 0.75f, 1f));           // fuste palido
        addBox(new Vector3f(gx, 8.4f, gz), new Vector3f(1.1f, 0.6f, 1.1f),
                new ColorRGBA(1f, 0.95f, 0.5f, 1f));               // faro (amarillo brillante)

        // El faro EMITE luz: un beacon calido visible en la oscuridad (te guia a el).
        PointLight beacon = new PointLight();
        beacon.setPosition(new Vector3f(gx, 8.4f, gz));
        beacon.setColor(new ColorRGBA(1f, 0.9f, 0.5f, 1f).mult(2f));
        beacon.setRadius(45f);
        rootNode.addLight(beacon);

        // Luces de NOCHE CERRADA: casi todo a oscuras; ves sobre todo con la linterna.
        DirectionalLight sun = new DirectionalLight();
        sun.setDirection(new Vector3f(-0.5f, -0.9f, -0.4f).normalizeLocal());
        sun.setColor(ColorRGBA.White.mult(0.10f)); // leve luz de luna
        rootNode.addLight(sun);

        AmbientLight ambient = new AmbientLight();
        ambient.setColor(ColorRGBA.White.mult(0.05f)); // minimo para no quedar 100% ciego
        rootNode.addLight(ambient);
    }

    /** Arranca el sistema de audio y el bucle de ambiente. */
    private void setupAudio() {
        sound = new SoundSystem(assetManager, rootNode);
        sound.startAmbient();
    }

    /** Niebla nocturna + linterna que sigue a la camara. */
    private void setupAtmosphere() {
        // Niebla: limita la vision a pocos metros (envuelve la escena en penumbra).
        FilterPostProcessor fpp = new FilterPostProcessor(assetManager);
        FogFilter fog = new FogFilter();
        fog.setFogColor(new ColorRGBA(0.02f, 0.02f, 0.05f, 1f)); // color de la noche
        fog.setFogDistance(35f);  // a partir de aqui la niebla domina
        fog.setFogDensity(2.2f);  // densidad (sube para niebla mas cerrada)
        fpp.addFilter(fog);
        viewPort.addProcessor(fpp);

        // Linterna: un foco estrecho que sale de la camara (se actualiza cada frame).
        flashlight = new SpotLight();
        flashlight.setSpotRange(26f);
        flashlight.setSpotInnerAngle(12f * FastMath.DEG_TO_RAD);
        flashlight.setSpotOuterAngle(24f * FastMath.DEG_TO_RAD);
        flashlight.setColor(flashlightColor);
        flashlight.setPosition(cam.getLocation());
        flashlight.setDirection(cam.getDirection());
        rootNode.addLight(flashlight);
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

    /** Anade un cuerpo rigido estatico (masa 0) para que colisione. */
    private void addStaticPhysics(Geometry g) {
        RigidBodyControl body = new RigidBodyControl(0f);
        g.addControl(body);
        bulletAppState.getPhysicsSpace().add(body);
    }

    private void addBox(Vector3f pos, Vector3f halfExtents, ColorRGBA color) {
        Geometry g = new Geometry("Box", new Box(halfExtents.x, halfExtents.y, halfExtents.z));
        g.setMaterial(litMaterial(color));
        g.setLocalTranslation(pos);
        obstacles.attachChild(g); // bloquea vista + colision
        addStaticPhysics(g);
    }

    private void attachCreatureVisual(Creature c, Spatial visual) {
        visual.setName("Creature_" + c.getId());
        visual.setLocalTranslation(c.getPosition());
        rootNode.attachChild(visual); // las criaturas NO bloquean la vista entre si
        c.setSpatial(visual);
    }

    // ------------------------------------------------------------- Documentos ----

    private void buildDocuments() {
        addDocument(new Document("doc_beach", "Nota en la arena",
                "Dia 0. Desperte en la playa, no se como llegue.\n"
                        + "Long Horse me miro fijo; creo que me salvo.\n"
                        + "Algo peor viene. Si lees esto: VETE de Beacon Point.",
                new Vector3f(0f, 0.5f, 8f), 3f));
        addDocument(new Document("doc_watcher", "Pagina arrancada",
                "Me encerre 12 horas. Lo veia por la ventana.\n"
                        + "Solo observaba. Cruzamos la mirada y algo tiro de mi pecho.\n"
                        + "Ya no puedo mirarme al espejo.",
                new Vector3f(-4f, 0.5f, 2f), 3f));
        addDocument(new Document("doc_forest", "Diario mojado",
                "Encontre lo que queda de Marcus en el bosque.\n"
                        + "Tres dias. No queda casi nada. El olor.\n"
                        + "El Fugitivo no se cansa: no te escondes, te huele.",
                new Vector3f(-10f, 0.5f, 4f), 3f));
    }

    private void addDocument(Document d) {
        documents.add(d);
        Geometry g = new Geometry("Doc_" + d.getId(), new Box(0.3f, 0.4f, 0.3f));
        g.setMaterial(litMaterial(new ColorRGBA(0.95f, 0.92f, 0.75f, 1f))); // papel palido
        g.setLocalTranslation(d.getPosition());
        rootNode.attachChild(g); // marcador (no bloquea la vista)
    }

    // ----------------------------------------------------------------- Input ----

    private void setupInput() {
        inputManager.addMapping("Forward", new KeyTrigger(KeyInput.KEY_W));
        inputManager.addMapping("Back", new KeyTrigger(KeyInput.KEY_S));
        inputManager.addMapping("Left", new KeyTrigger(KeyInput.KEY_A));
        inputManager.addMapping("Right", new KeyTrigger(KeyInput.KEY_D));
        inputManager.addMapping("Jump", new KeyTrigger(KeyInput.KEY_SPACE));
        inputManager.addMapping("Sprint", new KeyTrigger(KeyInput.KEY_LSHIFT));
        inputManager.addMapping("HoldBreath", new KeyTrigger(KeyInput.KEY_C));
        inputManager.addMapping("Crouch", new KeyTrigger(KeyInput.KEY_LCONTROL));
        inputManager.addMapping("Interact", new KeyTrigger(KeyInput.KEY_E));
        inputManager.addMapping("NextWave", new KeyTrigger(KeyInput.KEY_N)); // avanzar ola (prueba)
        inputManager.addMapping("Restart", new KeyTrigger(KeyInput.KEY_R));  // reiniciar al terminar
        inputManager.addMapping("Flashlight", new KeyTrigger(KeyInput.KEY_F)); // linterna on/off

        ActionListener listener = (name, pressed, tpf) -> {
            switch (name) {
                case "Forward" -> moveForward = pressed;
                case "Back" -> moveBackward = pressed;
                case "Left" -> moveLeft = pressed;
                case "Right" -> moveRight = pressed;
                case "Sprint" -> sprintHeld = pressed;
                case "Jump" -> {
                    if (pressed && player.isAlive()) {
                        playerBody.jump();
                    }
                }
                case "HoldBreath" -> player.setHoldingBreath(pressed);
                case "Crouch" -> {
                    player.setHidden(pressed);
                    playerBody.setDucked(pressed); // se agacha fisicamente
                }
                case "Interact" -> {
                    if (pressed) {
                        if (nearbyDoc != null) {
                            readingDoc = nearbyDoc;
                            readingTimer = 12f; // se muestra 12 s
                            nearbyDoc.markRead();
                        } else {
                            showBanner("No hay nada que leer aqui.");
                        }
                    }
                }
                case "NextWave" -> {
                    if (pressed && director.isPlaying()) {
                        waveManager.completeCurrentWave();
                    }
                }
                case "Restart" -> {
                    if (pressed && !director.isPlaying()) {
                        restartGame();
                    }
                }
                case "Flashlight" -> {
                    if (pressed) {
                        flashlightOn = !flashlightOn;
                        flashlight.setColor(flashlightOn ? flashlightColor : ColorRGBA.Black);
                    }
                }
                default -> { }
            }
        };
        inputManager.addListener(listener,
                "Forward", "Back", "Left", "Right", "Jump",
                "Sprint", "HoldBreath", "Crouch", "Interact", "NextWave", "Restart", "Flashlight");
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

        // Fin de partida (ganaste/perdiste): congela el juego y espera R para reiniciar.
        if (!director.isPlaying()) {
            playerBody.setWalkDirection(Vector3f.ZERO);
            player.setSprinting(false);
            if (sound != null) {
                sound.setThreatened(false); // corta el latido al terminar
            }
            wasThreatened = false;
            updateHud(false);
            return;
        }

        waveManager.update(tpf); // temporizador de auto-avance de olas
        radio.update(tpf);       // reproduce los mensajes de Alan encolados

        // --- Movimiento relativo a la camara, sobre el plano XZ ---
        Vector3f camDir = cam.getDirection().clone();
        camDir.y = 0f;
        camDir.normalizeLocal();
        Vector3f camLeft = cam.getLeft().clone();
        camLeft.y = 0f;
        camLeft.normalizeLocal();

        Vector3f walk = new Vector3f();
        if (moveForward) walk.addLocal(camDir);
        if (moveBackward) walk.subtractLocal(camDir);
        if (moveLeft) walk.addLocal(camLeft);
        if (moveRight) walk.subtractLocal(camLeft);

        boolean moving = walk.lengthSquared() > 0f;
        boolean sprinting = sprintHeld && moving && player.getStamina().canSprint();
        player.setSprinting(sprinting);

        if (moving) {
            walk.normalizeLocal().multLocal(sprinting ? SPRINT_SPEED : WALK_SPEED);
        }
        playerBody.setWalkDirection(walk);
        playerBody.setViewDirection(camDir);

        player.update(tpf);

        // La camara sigue al cuerpo (ojos a la altura adecuada).
        float eye = player.isHidden() ? DUCK_EYE : EYE_HEIGHT;
        cam.setLocation(playerNode.getWorldTranslation().add(0f, eye, 0f));

        // La linterna sale de la camara.
        flashlight.setPosition(cam.getLocation());
        flashlight.setDirection(cam.getDirection());

        // --- Muerte por caida ---
        float y = playerNode.getWorldTranslation().y;
        if (playerBody.isOnGround()) {
            if (wasAirborne && player.isAlive() && (fallApexY - y) > FATAL_FALL) {
                player.killInstantly(DeathCause.FALL);
            }
            wasAirborne = false;
            fallApexY = y;
        } else {
            wasAirborne = true;
            fallApexY = Math.max(fallApexY, y);
        }
        if (player.isAlive() && y < VOID_Y) {
            player.killInstantly(DeathCause.FALL); // cayo al vacio (trinchera/borde)
        }

        // --- Refugio: ¿esta el jugador bajo el techo? (seguro frente a aereos) ---
        Vector3f foot = playerNode.getWorldTranslation();
        boolean sheltered = foot.x > SHELTER_MIN_X && foot.x < SHELTER_MAX_X
                && foot.z > SHELTER_MIN_Z && foot.z < SHELTER_MAX_Z
                && foot.y < 3.4f; // bajo el techo, no encima
        player.setSheltered(sheltered);

        // --- Objetivo final (Ola 4): llegar al faro dispara uno de los 3 finales ---
        if (waveManager.currentWaveId() == 4
                && foot.x > GOAL_MIN_X && foot.x < GOAL_MAX_X
                && foot.z > GOAL_MIN_Z && foot.z < GOAL_MAX_Z) {
            director.winWithEnding(pickEnding());
            playerBody.setWalkDirection(Vector3f.ZERO);
            if (sound != null) {
                sound.setThreatened(false); // llegaste a salvo: corta el latido
            }
            wasThreatened = false;
            updateHud(false);
            return; // llegaste: que ninguna criatura te mate en la misma meta
        }

        // --- Criaturas: deteccion (Strategy) + contacto letal (interfaz Mortal) ---
        boolean threatened = false;
        for (Creature c : creatures) {
            if (!c.isActive()) {
                continue;
            }
            CreatureState st = c.think(player, tpf); // FSM: chase / search / return
            if (st == CreatureState.CHASING) {
                threatened = true;
            }
            // Solo mata al tocar si esta ATACANDO (CHASING normal, o el aplastamiento
            // del Bridge Worm tras su aviso). Si te perdio no mata: asi el refugio y
            // escapar de la zona del Worm realmente te protegen.
            if (c.isAttacking() && c.isHostile() && player.isAlive()
                    && c.isContacting(player.getPerceptionLocation())) {
                player.killInstantly(DeathCause.CREATURE_CONTACT);
            }
        }

        // --- Audio reactivo: stinger al ser detectado + latido mientras hay amenaza ---
        if (sound != null) {
            if (threatened && !wasThreatened) {
                sound.playDetection();
            }
            sound.setThreatened(threatened);
        }
        wasThreatened = threatened;

        // --- Cordura: baja bajo amenaza, se recupera a salvo ---
        if (threatened) {
            player.getSanity().drain(tpf);
        } else {
            player.getSanity().regen(tpf);
        }

        // --- Cordura a 0: te quiebras (muerte; cuesta voluntad, respawn con cordura llena) ---
        if (player.isAlive() && player.getSanity().normalized() <= 0f) {
            player.killInstantly(DeathCause.SANITY);
        }

        // --- Documentos: nota al alcance + temporizador de lectura ---
        nearbyDoc = null;
        for (Document d : documents) {
            if (d.isNear(foot)) {
                nearbyDoc = d;
                break;
            }
        }
        if (readingTimer > 0f) {
            readingTimer -= tpf;
            if (readingTimer <= 0f) {
                readingDoc = null;
            }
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
        int activos = 0;
        int persiguiendo = 0;
        int buscando = 0;
        for (Creature c : creatures) {
            if (c.isActive() && c.isHostile()) { // las benevolas no cuentan como enemigos
                activos++;
                if (c.getState() == CreatureState.CHASING) {
                    persiguiendo++;
                } else if (c.getState() == CreatureState.SEARCHING) {
                    buscando++;
                }
            }
        }

        int leidos = 0;
        for (Document d : documents) {
            if (d.isRead()) {
                leidos++;
            }
        }

        String estado;
        switch (director.getState()) {
            case WON -> {
                String fin = switch (director.getEnding()) {
                    case FALSE_ESCAPE -> "FINAL 1 - Falsa Huida: escapas en bote, pero en el horizonte algo enorme se mueve hacia ti. Nunca hubo escape.";
                    case ALANS_TRUTH -> "FINAL 2 - La Verdad de Alan: el faro era el cebo. Cartoon Cat sonrie detras de Alan: 'siempre fuiste la cena'.";
                    case THE_LOOP -> "FINAL 3 - El Bucle: despiertas en la playa. El cadaver de la arena eres tu. Ya paso infinitas veces.";
                    default -> "Sobreviviste todas las olas... por ahora.";
                };
                estado = ">>> LLEGASTE AL FARO <<<\n" + fin + "\nPulsa R para volver a jugar.\n\n";
            }
            case LOST -> estado = ">>> GAME OVER: te quebraste <<<\nPulsa R para volver a jugar.\n\n";
            default -> estado = "";
        }

        String text = estado
                + "OLAS DE BEACON POINT - Fase 1 (Java/jME)\n"
                + (radio.hasMessage() ? "RADIO (Alan Graves): " + radio.current() + "\n" : "")
                + "Vida: " + (player.isAlive() ? "VIVO" : "MUERTO")
                + "   Voluntad: " + (director.getMaxDeaths() - director.getDeaths()) + "/" + director.getMaxDeaths() + "\n"
                + "Stamina: " + pct(player.getStamina().normalized())
                + (player.getStamina().isExhausted() ? " (agotado)" : (player.isSprinting() ? " (corriendo)" : "")) + "\n"
                + "Cordura: " + pct(player.getSanity().normalized())
                + (threatened ? " (amenaza cerca)" : "") + "\n"
                + "Sigilo: " + (player.isHidden() ? "AGACHADO" : "de pie")
                + "   Respiracion: " + (player.isHoldingBreath() ? "contenida" : "normal")
                + "   Refugio: " + (player.isSheltered() ? "SI" : "no") + "\n"
                + "Ola actual: " + waveManager.currentWaveId()
                + "   Enemigos: " + activos + " (persiguiendo: " + persiguiendo + ", buscando: " + buscando + ")\n"
                + (waveManager.currentWaveId() == 4 && director.isPlaying()
                        ? ">> OBJETIVO: corre al FARO (torre amarilla brillante, esquina)\n" : "")
                + "Documentos: " + leidos + "/" + documents.size()
                + (nearbyDoc != null && readingDoc == null ? "   [E] leer: " + nearbyDoc.getTitle() : "") + "\n"
                + "WASD mover - Shift correr - Space saltar - Ctrl agacharse - C respiracion - F linterna - E leer nota - N siguiente ola\n"
                + (readingDoc != null ? "\n[ " + readingDoc.getTitle() + " ]\n" + readingDoc.getBody() + "\n" : "")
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

    /** Encola los mensajes de Alan Graves para la ola que empieza. */
    private void enqueueRadioFor(int waveId) {
        switch (waveId) {
            case 0 -> {
                radio.enqueue("...prueba de sonido... soy Alan Graves. Si sigues vivo, escucha.");
                radio.enqueue("Las olas vienen por turnos. Lo que ves ahora no muerde. Lo que sigue, si.");
            }
            case 1 -> radio.enqueue("Ola uno. Ya no estan de tu lado. Corre de los lentos, escondete del que observa.");
            case 2 -> radio.enqueue("Ola dos. El del cielo no te suelta: metete bajo techo. Al rojo solo lo pierdes con distancia.");
            case 3 -> {
                radio.enqueue("Ola tres. No cruces por donde algo se arquea sobre el suelo.");
                radio.enqueue("Y el de las sirenas te OYE. Silencio, o estas muerto.");
                radio.enqueue("Dicen que hay salida en el faro. No se si creerlo.");
            }
            case 4 -> {
                radio.enqueue("Esta aqui. Lo imposible. No luches, nadie puede.");
                radio.enqueue("CORRE AL FARO. Te guio desde aqui.");
                radio.enqueue("...¿o te estoy guiando hacia aqui?");
            }
            default -> { }
        }
    }

    /** Elige el final segun como llegaste al faro (usa los sistemas: cordura/muertes). */
    private GameDirector.Ending pickEnding() {
        if (player.getSanity().normalized() < 0.30f) {
            return GameDirector.Ending.THE_LOOP;      // te quebraste: el bucle (manda)
        }
        if (director.getDeaths() == 0) {
            return GameDirector.Ending.FALSE_ESCAPE;   // llegaste intacto: falsa huida
        }
        return GameDirector.Ending.ALANS_TRUTH;         // por los pelos: la verdad de Alan
    }

    /** Vuelve a empezar desde la Ola 0 tras ganar o perder. */
    private void restartGame() {
        director.reset();
        player.respawnAt(startPos);
        player.setSprinting(false);
        player.setHoldingBreath(false);
        player.setHidden(false);
        playerBody.setDucked(false);
        wasAirborne = false;
        fallApexY = startPos.y;
        readingDoc = null;
        readingTimer = 0f;
        nearbyDoc = null;
        radio.clear(); // se vuelve a llenar al arrancar la Ola 0 en restart
        if (sound != null) {
            sound.setThreatened(false); // arranque de audio limpio
        }
        wasThreatened = false;
        for (Document d : documents) {
            d.resetRead();
        }
        for (Creature c : creatures) {
            c.resetToHome();
        }
        waveManager.restart();
        showBanner("Reiniciado. Sobrevive.");
    }
}
