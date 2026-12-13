package com.olas.domain;

import com.jme3.math.Vector3f;

/**
 * Lo que un SENTIDO necesita consultar de un objetivo (SOLID: ISP + DIP).
 * Las criaturas y sus sentidos dependen de esta abstraccion, no de la clase
 * concreta del jugador: cualquier actor percibible podria implementarla.
 */
public interface Perceivable {

    /** Posicion a usar para distancia / linea de vision. */
    Vector3f getPerceptionLocation();

    /** True si esta escondido (invisible para la Vista; el Olfato lo ignora). */
    boolean isHiddenFromSight();

    /** True si esta generando ruido audible (para el Oido). */
    boolean isEmittingNoise();

    /** True si sigue "presente" y percibible (vivo). */
    boolean isPerceivable();

    /** True si esta bajo techo / a cubierto del cielo (las criaturas aereas no lo ven). */
    default boolean isSheltered() {
        return false;
    }
}
