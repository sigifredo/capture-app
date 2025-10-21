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

#ifndef RTSPWIDGET_HPP
#define RTSPWIDGET_HPP

// Qt
#include <QWidget>

class CaptureController;
class QLabel;

class RTSPWidget : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructor de RTSPWidget.
     *
     * @param parent QWidget padre opcional.
     *
     */
    explicit RTSPWidget(QWidget *parent = nullptr);

public slots:
    void startCamera();
    void stopCamera();

protected:
    void resizeEvent(QResizeEvent *e);

private:
    CaptureController *controller_; /**< Controlador de captura. */
    QLabel *preview_;               /**< Widget de vista previa de video. */
    QSize targetSize_;

private slots:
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
