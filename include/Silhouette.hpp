/**
 * CaptureApp - Herramienta de captura de imagen y metadatos.
 * Copyright (C) 2025 Sigifredo Escobar Gómez
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef SILHOUETTE_HPP
#define SILHOUETTE_HPP

// Qt
#include <QImage>

/**
 * @enum MaskPolarity
 * @brief Define la polaridad de la máscara binaria.
 *
 * Permite controlar si la silueta detectada se representa en blanco
 * sobre fondo negro, o al revés.
 *
 * - ForegroundWhite: la silueta aparece en 255 (blanco) y el fondo en 0 (negro).
 * - ForegroundBlack: la silueta aparece en 0 (negro) y el fondo en 255 (blanco).
 *
 */
enum class MaskPolarity
{
    ForegroundWhite, /**< Silueta = 255, fondo = 0. */
    ForegroundBlack  /**< Silueta = 0,   fondo = 255. */
};

/**
 * @class Silhouette
 * @brief Utilidad para extraer y procesar máscaras de silueta desde un frame de cámara.
 *
 * Esta clase ofrece funciones estáticas para:
 * - Convertir un frame en una máscara binaria de la silueta del usuario.
 * - Elegir la polaridad de la máscara (silueta blanca o negra).
 * - Invertir una máscara ya existente.
 *
 * Se utiliza como etapa previa para generar el emisor de partículas
 * en el prototipo de espejo digital descrito en la propuesta artística
 * (fase de Z simulada):contentReference[oaicite:0]{index=0}.
 *
 */
class Silhouette
{
public:
    /**
     * @brief Extrae una máscara binaria a partir de un frame.
     *
     * @param frame Imagen de entrada (QImage en escala de grises o RGB).
     * @param polarity Define si la silueta resultante será blanca o negra.
     *
     * @return QImage en formato de 8 bits con valores 0/255.
     *
     */
    static QImage extractMask(const QImage &frame, MaskPolarity polarity = MaskPolarity::ForegroundWhite);

    /**
     * @brief Invierte una máscara binaria existente.
     *
     * Los píxeles con valor 0 pasan a 255, y los de 255 pasan a 0.
     * También funciona con máscaras en escala de grises (invierte 0–255).
     *
     * @param mask Imagen de entrada en formato de 8 bits.
     *
     * @return Nueva QImage con polaridad invertida.
     *
     */
    static QImage invertMask(const QImage &mask);
};

#endif