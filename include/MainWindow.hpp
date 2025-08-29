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

#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

// Qt
#include <QMainWindow>
#include <QPointer>

class QLabel;
class QPushButton;
class QComboBox;
class QProgressBar;
class CaptureController;
class ParticlesView;
class ParticleSystem;

/**
 * @class MainWindow
 * @brief Ventana principal de la aplicación.
 *
 * Hereda de QMainWindow e integra:
 *  - Vista previa en vivo del feed de cámara.
 *  - Barra de progreso y etiqueta de enfoque.
 *  - ComboBox para selección de cámara.
 *  - Botón de captura que guarda imagen y metadatos en disco.
 *
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor de MainWindow.
     *
     * @param parent QWidget padre opcional.
     *
     */
    explicit MainWindow(QWidget *parent = nullptr);

private:
    CaptureController *controller_;  /**< Controlador de captura. */
    QComboBox *deviceCombo_;         /**< Selector de dispositivos de cámara. */
    QProgressBar *focusBar_;         /**< Barra para visualización gráfica de enfoque. */
    QLabel *focusLabel_;             /**< Etiqueta para mostrar score de enfoque. */
    QImage lastFrame_;               /**< Último frame recibido (para capturar a archivo). */
    QLabel *maskPreview_;            /**< Widget de vista previa de video. */
    ParticlesView *particlesView_;   /**< Vista OpenGL para renderizar la nube de partículas. */
    ParticleSystem *particleSystem_; /**< Lógica del sistema de partículas 3D simuladas. */
    QLabel *preview_;                /**< Widget de vista previa de video. */

private slots:
    /**
     * @brief Slot ejecutado cuando el usuario presiona el botón de captura.
     *
     */
    void onCaptureClicked();

    /**
     * @brief Slot ejecutado cuando se cambia de dispositivo en el ComboBox.
     *
     * @param index Índice del dispositivo seleccionado.
     *
     */
    void onDeviceChanged(const int &index);

    /**
     * @brief Slot ejecutado al recibir un nuevo frame de cámara.
     *
     * @param img Imagen RGB.
     * @param focusScore Métrica de enfoque calculada.
     *
     */
    void onFrameArrived(const QImage &img, const double &focusScore);
};

#endif