package com.olas.creatures;

import com.jme3.material.Material;
import com.jme3.math.ColorRGBA;
import com.jme3.scene.Geometry;
import com.jme3.scene.Node;
import com.jme3.scene.shape.Box;

import java.util.function.Function;

/**
 * Construye la SILUETA (greybox) de cada criatura a partir de cajas simples.
 * Responsabilidad unica: dar forma/proporcion reconocible por criatura, sin modelos
 * ni texturas todavia. Cada silueta es un {@link Node} con los PIES en y=0 local,
 * de modo que al colocar el nodo en la posicion (de suelo) de la criatura, la figura
 * queda de pie sobre el suelo.
 *
 * No conoce la logica de las criaturas: Main le pide "la del long horse", etc. El
 * material se crea mediante la fabrica inyectada (la misma litMaterial de Main), asi
 * esta clase no depende de jME mas alla de la geometria.
 */
public final class CreatureVisuals {

    // Acentos compartidos (ojos, bocas, placas) independientes del color base.
    private static final ColorRGBA BONE = new ColorRGBA(0.95f, 0.95f, 0.98f, 1f);
    private static final ColorRGBA DARK = new ColorRGBA(0.05f, 0.05f, 0.06f, 1f);
    private static final ColorRGBA EYES = new ColorRGBA(0.95f, 0.90f, 0.45f, 1f);

    private final Function<ColorRGBA, Material> mat;

    public CreatureVisuals(Function<ColorRGBA, Material> materialFactory) {
        this.mat = materialFactory;
    }

    // ---- Ola 0: benevolas (presagio) -------------------------------------------

    /** Long Horse: cuerpo diminuto, patas, cuello imposible y cabeza pequena. */
    public Node longHorse(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 1.0f, 0f, 0.5f, 0.4f, 0.9f);              // torso
        legs(n, body, 0.35f, 0.75f, 0.12f, 0.5f);                   // 4 patas
        box(n, body, 0f, 3.6f, 0.2f, 0.16f, 2.2f, 0.16f);          // cuello larguisimo
        box(n, body, 0f, 6.0f, 0.5f, 0.28f, 0.25f, 0.45f);        // cabeza pequena adelante
        return n;
    }

    /** Big Charlie: gigante larguirucho, extremidades finas y largas, cabeza chica. */
    public Node bigCharlie(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, -0.25f, 1.4f, 0f, 0.18f, 1.4f, 0.18f);       // pierna izq
        box(n, body, 0.25f, 1.4f, 0f, 0.18f, 1.4f, 0.18f);        // pierna der
        box(n, body, 0f, 3.8f, 0f, 0.45f, 1.0f, 0.3f);            // torso alto
        box(n, body, -0.65f, 3.6f, 0f, 0.13f, 1.2f, 0.13f);      // brazo izq
        box(n, body, 0.65f, 3.6f, 0f, 0.13f, 1.2f, 0.13f);       // brazo der
        box(n, body, 0f, 5.15f, 0f, 0.28f, 0.3f, 0.28f);         // cabeza chica
        return n;
    }

    // ---- Ola 1: los exploradores ------------------------------------------------

    /** Sticker Face: humanoide con una "cara-pegatina" blanca y plana al frente. */
    public Node stickerFace(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, -0.2f, 0.55f, 0f, 0.17f, 0.55f, 0.17f);     // pierna izq
        box(n, body, 0.2f, 0.55f, 0f, 0.17f, 0.55f, 0.17f);      // pierna der
        box(n, body, 0f, 1.45f, 0f, 0.4f, 0.5f, 0.25f);          // torso
        box(n, body, 0f, 2.2f, 0f, 0.28f, 0.3f, 0.22f);          // cabeza
        box(n, mat.apply(BONE), 0f, 2.2f, 0.24f, 0.26f, 0.28f, 0.04f); // placa-cara blanca
        return n;
    }

    /** The Watcher: columna/manto inmovil, cabeza ancha y DOS ojos que miran. */
    public Node watcher(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 1.0f, 0f, 0.5f, 1.0f, 0.4f);            // manto (columna)
        box(n, body, 0f, 2.3f, 0f, 0.35f, 0.35f, 0.3f);          // cabeza ancha
        Material eye = mat.apply(EYES);
        box(n, eye, -0.13f, 2.38f, 0.3f, 0.07f, 0.05f, 0.03f);   // ojo izq
        box(n, eye, 0.13f, 2.38f, 0.3f, 0.07f, 0.05f, 0.03f);    // ojo der
        return n;
    }

    // ---- Ola 2: el colapso ------------------------------------------------------

    /** God of Birds: entidad AEREA (flota); masa central y amplias alas. */
    public Node godOfBirds(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 3.2f, 0f, 0.6f, 0.5f, 0.6f);            // masa central (en el aire)
        box(n, body, -1.8f, 3.2f, 0f, 1.3f, 0.12f, 0.5f);        // ala izq
        box(n, body, 1.8f, 3.2f, 0f, 1.3f, 0.12f, 0.5f);         // ala der
        box(n, body, 0f, 3.2f, -0.9f, 0.2f, 0.15f, 0.6f);        // cola
        return n;
    }

    /** Fugitive: humanoide encorvado hacia delante (rastrea por olfato). */
    public Node fugitive(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, -0.22f, 0.6f, 0f, 0.18f, 0.6f, 0.18f);      // pierna izq
        box(n, body, 0.22f, 0.6f, 0f, 0.18f, 0.6f, 0.18f);       // pierna der
        box(n, body, 0f, 1.5f, 0.15f, 0.4f, 0.6f, 0.35f);        // torso inclinado
        box(n, body, -0.5f, 1.4f, 0.15f, 0.12f, 0.6f, 0.12f);    // brazo izq
        box(n, body, 0.5f, 1.4f, 0.15f, 0.12f, 0.6f, 0.12f);     // brazo der
        box(n, body, 0f, 2.0f, 0.35f, 0.25f, 0.25f, 0.3f);       // cabeza adelantada (olfateando)
        return n;
    }

    // ---- Ola 3: el desgarre -----------------------------------------------------

    /** Bridge Worm: coloso segmentado que emerge del suelo, con fauces arriba. */
    public Node bridgeWorm(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 0.8f, 0f, 1.0f, 0.8f, 1.0f);            // segmento base
        box(n, body, 0f, 2.3f, 0f, 0.85f, 0.8f, 0.85f);          // segmento medio
        box(n, body, 0f, 3.7f, 0f, 0.7f, 0.7f, 0.7f);            // segmento superior
        box(n, body, 0f, 4.8f, 0f, 0.95f, 0.45f, 0.95f);         // anillo de fauces
        box(n, mat.apply(DARK), 0f, 5.0f, 0f, 0.5f, 0.4f, 0.5f); // boca (hueco oscuro)
        return n;
    }

    /** Siren Head: poste altisimo y delgado con DOS cabezas-sirena arriba. */
    public Node sirenHead(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 2.6f, 0f, 0.22f, 2.6f, 0.22f);          // cuerpo-poste
        box(n, body, 0f, 5.1f, 0f, 0.5f, 0.1f, 0.15f);           // travesano
        box(n, body, -0.3f, 5.6f, 0f, 0.3f, 0.5f, 0.3f);         // sirena izq
        box(n, body, 0.3f, 5.6f, 0f, 0.3f, 0.5f, 0.3f);          // sirena der
        return n;
    }

    // ---- Ola 4: lo que no se puede probar --------------------------------------

    /** Cartoon Cat: felino caricaturesco alto, cabezon, con sonrisa y orejas. */
    public Node cartoonCat(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, -0.3f, 0.9f, 0f, 0.15f, 0.9f, 0.15f);       // pierna izq
        box(n, body, 0.3f, 0.9f, 0f, 0.15f, 0.9f, 0.15f);        // pierna der
        box(n, body, 0f, 2.3f, 0f, 0.4f, 0.7f, 0.3f);            // torso
        box(n, body, -0.6f, 2.2f, 0f, 0.12f, 0.8f, 0.12f);       // brazo izq
        box(n, body, 0.6f, 2.2f, 0f, 0.12f, 0.8f, 0.12f);        // brazo der
        box(n, body, 0f, 3.4f, 0f, 0.55f, 0.5f, 0.45f);          // cabezon
        box(n, body, -0.3f, 3.95f, 0f, 0.14f, 0.25f, 0.1f);      // oreja izq
        box(n, body, 0.3f, 3.95f, 0f, 0.14f, 0.25f, 0.1f);       // oreja der
        box(n, mat.apply(DARK), 0f, 3.2f, 0.45f, 0.4f, 0.08f, 0.05f); // sonrisa (negra)
        return n;
    }

    /** The Rake: palido, agazapado y bajo, con brazos largos hacia delante. */
    public Node theRake(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        box(n, body, 0f, 0.6f, 0f, 0.35f, 0.3f, 0.7f);           // torso horizontal (agazapado)
        box(n, body, -0.3f, 0.5f, 0.55f, 0.12f, 0.12f, 0.6f);    // brazo izq hacia delante
        box(n, body, 0.3f, 0.5f, 0.55f, 0.12f, 0.12f, 0.6f);     // brazo der hacia delante
        box(n, body, -0.3f, 0.4f, -0.4f, 0.12f, 0.4f, 0.12f);    // pierna izq atras
        box(n, body, 0.3f, 0.4f, -0.4f, 0.12f, 0.4f, 0.12f);     // pierna der atras
        box(n, body, 0f, 0.9f, 0.6f, 0.22f, 0.22f, 0.25f);       // cabeza baja y adelantada
        return n;
    }

    // ---- helpers ----------------------------------------------------------------

    private Node node() {
        return new Node("creature_vis");
    }

    /** Cuatro patas simetricas (para cuadrupedos como el long horse). */
    private void legs(Node parent, Material m, float dx, float cy, float half, float dz) {
        box(parent, m, -dx, cy, dz, half, cy, half);
        box(parent, m, dx, cy, dz, half, cy, half);
        box(parent, m, -dx, cy, -dz, half, cy, half);
        box(parent, m, dx, cy, -dz, half, cy, half);
    }

    /** Anade una caja hija centrada en (cx,cy,cz) con medios-extents (hx,hy,hz). */
    private void box(Node parent, Material m, float cx, float cy, float cz,
                     float hx, float hy, float hz) {
        Geometry g = new Geometry("part", new Box(hx, hy, hz));
        g.setMaterial(m);
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }
}
