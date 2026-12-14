package com.olas.creatures;

import com.jme3.material.Material;
import com.jme3.math.ColorRGBA;
import com.jme3.math.FastMath;
import com.jme3.scene.Geometry;
import com.jme3.scene.Node;
import com.jme3.scene.shape.Box;
import com.jme3.scene.shape.Cylinder;
import com.jme3.scene.shape.Sphere;
import com.jme3.scene.shape.Torus;

import java.util.function.Function;

/**
 * Construye la SILUETA (greybox) de cada criatura a partir de primitivas: esferas
 * (cabezas/masas), cilindros (extremidades/cuellos/postes), elipsoides (torsos) y
 * alguna caja/toroide para detalles. Objetivo: proporciones reconocibles y formas
 * ORGANICAS (no cubicas), sin modelos ni texturas todavia.
 *
 * Cada silueta es un {@link Node} con los PIES en y=0 local, de modo que al colocar
 * el nodo en la posicion (de suelo) de la criatura, la figura queda de pie sobre el
 * suelo. El material se crea con la fabrica inyectada (la misma litMaterial de Main),
 * asi esta clase no conoce la logica de las criaturas.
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

    /** Long Horse: cuerpo diminuto, patas finas, cuello imposible y cabeza pequena. */
    public Node longHorse(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        ovoid(n, body, 0f, 1.0f, 0f, 0.5f, 0.4f, 0.9f);            // torso
        cylY(n, body, -0.35f, 0.75f, 0.5f, 0.1f, 1.5f);            // 4 patas
        cylY(n, body, 0.35f, 0.75f, 0.5f, 0.1f, 1.5f);
        cylY(n, body, -0.35f, 0.75f, -0.5f, 0.1f, 1.5f);
        cylY(n, body, 0.35f, 0.75f, -0.5f, 0.1f, 1.5f);
        cylY(n, body, 0f, 3.6f, 0.2f, 0.16f, 4.4f);               // cuello larguisimo
        ovoid(n, body, 0f, 6.0f, 0.5f, 0.28f, 0.25f, 0.45f);      // cabeza pequena adelante
        return n;
    }

    /** Big Charlie: gigante larguirucho, extremidades finas y largas, cabeza chica. */
    public Node bigCharlie(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        cylY(n, body, -0.25f, 1.4f, 0f, 0.18f, 2.8f);             // pierna izq
        cylY(n, body, 0.25f, 1.4f, 0f, 0.18f, 2.8f);              // pierna der
        ovoid(n, body, 0f, 3.8f, 0f, 0.45f, 1.0f, 0.3f);          // torso alto
        cylY(n, body, -0.65f, 3.6f, 0f, 0.13f, 2.4f);             // brazo izq
        cylY(n, body, 0.65f, 3.6f, 0f, 0.13f, 2.4f);              // brazo der
        sphere(n, body, 0f, 5.15f, 0f, 0.29f);                    // cabeza chica
        return n;
    }

    // ---- Ola 1: los exploradores ------------------------------------------------

    /** Sticker Face: humanoide con una "cara-pegatina" blanca y plana al frente. */
    public Node stickerFace(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        cylY(n, body, -0.2f, 0.55f, 0f, 0.17f, 1.1f);             // pierna izq
        cylY(n, body, 0.2f, 0.55f, 0f, 0.17f, 1.1f);              // pierna der
        ovoid(n, body, 0f, 1.45f, 0f, 0.4f, 0.5f, 0.25f);         // torso
        ovoid(n, body, 0f, 2.2f, 0f, 0.28f, 0.3f, 0.22f);         // cabeza
        box(n, mat.apply(BONE), 0f, 2.2f, 0.24f, 0.26f, 0.28f, 0.04f); // placa-cara blanca
        return n;
    }

    /** The Watcher: columna/manto inmovil, cabeza esferica y DOS ojos que miran. */
    public Node watcher(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        ovoid(n, body, 0f, 1.0f, 0f, 0.5f, 1.0f, 0.4f);           // manto (columna)
        sphere(n, body, 0f, 2.3f, 0f, 0.35f);                     // cabeza
        Material eye = mat.apply(EYES);
        sphere(n, eye, -0.13f, 2.38f, 0.33f, 0.07f);              // ojo izq
        sphere(n, eye, 0.13f, 2.38f, 0.33f, 0.07f);               // ojo der
        return n;
    }

    // ---- Ola 2: el colapso ------------------------------------------------------

    /** God of Birds: entidad AEREA (flota); masa central y amplias alas. */
    public Node godOfBirds(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        ovoid(n, body, 0f, 3.2f, 0f, 0.6f, 0.5f, 0.6f);           // masa central (en el aire)
        box(n, body, -1.8f, 3.2f, 0f, 1.3f, 0.12f, 0.5f);         // ala izq
        box(n, body, 1.8f, 3.2f, 0f, 1.3f, 0.12f, 0.5f);          // ala der
        box(n, body, 0f, 3.2f, -0.9f, 0.2f, 0.15f, 0.6f);         // cola
        return n;
    }

    /** Fugitive: humanoide encorvado hacia delante (rastrea por olfato). */
    public Node fugitive(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        cylY(n, body, -0.22f, 0.6f, 0f, 0.18f, 1.2f);             // pierna izq
        cylY(n, body, 0.22f, 0.6f, 0f, 0.18f, 1.2f);              // pierna der
        ovoid(n, body, 0f, 1.5f, 0.15f, 0.4f, 0.6f, 0.35f);       // torso inclinado
        cylY(n, body, -0.5f, 1.4f, 0.15f, 0.12f, 1.2f);           // brazo izq
        cylY(n, body, 0.5f, 1.4f, 0.15f, 0.12f, 1.2f);            // brazo der
        ovoid(n, body, 0f, 2.0f, 0.35f, 0.25f, 0.25f, 0.3f);      // cabeza adelantada (olfateando)
        return n;
    }

    // ---- Ola 3: el desgarre -----------------------------------------------------

    /** Bridge Worm: coloso segmentado que emerge del suelo, con fauces (anillo) arriba. */
    public Node bridgeWorm(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        ovoid(n, body, 0f, 0.8f, 0f, 1.0f, 0.8f, 1.0f);           // segmento base
        ovoid(n, body, 0f, 2.3f, 0f, 0.85f, 0.8f, 0.85f);         // segmento medio
        sphere(n, body, 0f, 3.7f, 0f, 0.7f);                      // segmento superior
        ring(n, body, 0f, 4.8f, 0f, 0.22f, 0.8f);                 // anillo de fauces (toroide)
        sphere(n, mat.apply(DARK), 0f, 4.9f, 0f, 0.5f);           // boca (hueco oscuro)
        return n;
    }

    /** Siren Head: poste altisimo y delgado con DOS cabezas-sirena arriba. */
    public Node sirenHead(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        cylY(n, body, 0f, 2.6f, 0f, 0.22f, 5.2f);                 // cuerpo-poste
        box(n, body, 0f, 5.1f, 0f, 0.5f, 0.1f, 0.15f);            // travesano
        cylY(n, body, -0.3f, 5.6f, 0f, 0.3f, 1.0f);               // sirena izq
        cylY(n, body, 0.3f, 5.6f, 0f, 0.3f, 1.0f);                // sirena der
        return n;
    }

    // ---- Ola 4: lo que no se puede probar --------------------------------------

    /** Cartoon Cat: felino caricaturesco alto, cabezon redondo, con sonrisa y orejas. */
    public Node cartoonCat(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        cylY(n, body, -0.3f, 0.9f, 0f, 0.15f, 1.8f);              // pierna izq
        cylY(n, body, 0.3f, 0.9f, 0f, 0.15f, 1.8f);               // pierna der
        ovoid(n, body, 0f, 2.3f, 0f, 0.4f, 0.7f, 0.3f);           // torso
        cylY(n, body, -0.6f, 2.2f, 0f, 0.12f, 1.6f);              // brazo izq
        cylY(n, body, 0.6f, 2.2f, 0f, 0.12f, 1.6f);               // brazo der
        ovoid(n, body, 0f, 3.4f, 0f, 0.55f, 0.5f, 0.45f);         // cabezon redondo
        box(n, body, -0.3f, 3.95f, 0f, 0.14f, 0.25f, 0.1f);       // oreja izq
        box(n, body, 0.3f, 3.95f, 0f, 0.14f, 0.25f, 0.1f);        // oreja der
        box(n, mat.apply(DARK), 0f, 3.2f, 0.45f, 0.4f, 0.08f, 0.05f); // sonrisa (negra)
        return n;
    }

    /** The Rake: palido, agazapado y bajo, con brazos largos hacia delante. */
    public Node theRake(ColorRGBA color) {
        Node n = node();
        Material body = mat.apply(color);
        ovoid(n, body, 0f, 0.6f, 0f, 0.35f, 0.3f, 0.7f);          // torso horizontal (agazapado)
        cylZ(n, body, -0.3f, 0.5f, 0.55f, 0.1f, 1.2f);            // brazo izq hacia delante
        cylZ(n, body, 0.3f, 0.5f, 0.55f, 0.1f, 1.2f);             // brazo der hacia delante
        cylY(n, body, -0.3f, 0.4f, -0.4f, 0.12f, 0.8f);           // pierna izq atras
        cylY(n, body, 0.3f, 0.4f, -0.4f, 0.12f, 0.8f);            // pierna der atras
        sphere(n, body, 0f, 0.9f, 0.6f, 0.22f);                   // cabeza baja y adelantada
        return n;
    }

    // ---- helpers ----------------------------------------------------------------

    private Node node() {
        return new Node("creature_vis");
    }

    /** Esfera (cabezas, masas). */
    private void sphere(Node parent, Material m, float cx, float cy, float cz, float r) {
        Geometry g = new Geometry("part", new Sphere(14, 14, r));
        g.setMaterial(m);
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }

    /** Elipsoide (torsos): esfera unitaria escalada de forma no uniforme. */
    private void ovoid(Node parent, Material m, float cx, float cy, float cz,
                       float sx, float sy, float sz) {
        Geometry g = new Geometry("part", new Sphere(14, 14, 1f));
        g.setMaterial(m);
        g.setLocalScale(sx, sy, sz);
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }

    /** Cilindro con su longitud en el eje Y (vertical: patas, cuellos, postes). */
    private void cylY(Node parent, Material m, float cx, float cy, float cz,
                      float radius, float height) {
        Geometry g = cylinder(m, radius, height);
        g.rotate(-FastMath.HALF_PI, 0f, 0f); // la longitud por defecto va en Z -> pasa a Y
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }

    /** Cilindro con su longitud en el eje Z (brazos que apuntan al frente). */
    private void cylZ(Node parent, Material m, float cx, float cy, float cz,
                      float radius, float height) {
        Geometry g = cylinder(m, radius, height);
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }

    private Geometry cylinder(Material m, float radius, float height) {
        Geometry g = new Geometry("part", new Cylinder(8, 12, radius, height, true));
        g.setMaterial(m);
        return g;
    }

    /** Anillo/toroide tumbado (boca del worm). innerR = grosor del tubo, outerR = radio. */
    private void ring(Node parent, Material m, float cx, float cy, float cz,
                      float innerR, float outerR) {
        Geometry g = new Geometry("part", new Torus(16, 12, innerR, outerR));
        g.setMaterial(m);
        g.rotate(-FastMath.HALF_PI, 0f, 0f); // acuesta el anillo (abertura hacia arriba)
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }

    /** Caja (detalles angulares: alas, orejas, sonrisa, placa-cara, travesano). */
    private void box(Node parent, Material m, float cx, float cy, float cz,
                     float hx, float hy, float hz) {
        Geometry g = new Geometry("part", new Box(hx, hy, hz));
        g.setMaterial(m);
        g.setLocalTranslation(cx, cy, cz);
        parent.attachChild(g);
    }
}
