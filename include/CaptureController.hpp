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

#ifndef CAPTURECONTROLLER_HPP
#define CAPTURECONTROLLER_HPP

// Qt
#include <QObject>
#include <QVideoFrame>
#include <QMutex>
#include <RTSPWorker.hpp>

class QCamera;
class QCameraDevice;
class QMediaCaptureSession;
class QVideoSink;
class QMediaPlayer;

class CaptureController : public QObject
{
    Q_OBJECT

public:
    explicit CaptureController(QObject *parent = nullptr);
    ~CaptureController();

    QStringList availableDeviceNames() const;
    void startCamera(const int &deviceIndex);
    void startRtsp(const QUrl &url);
    void startRtspPipeline(const QString &pipeline);
    void stop();

signals:
    void frameReady(const QImage &image, const double &focusScore);

private:
    double computeFocusScore(const QImage &grayscale) const; // Laplacian variance

    QCamera *camera_;
    QList<QCameraDevice> devices_;
    QMediaCaptureSession *session_;
    QVideoSink *sink_;
    QMediaPlayer *player_;

    // --- NUEVOS: para procesar sin bloquear UI ---
    mutable QMutex lastFrameMutex_;
    QVideoFrame lastFrame_;
    QAtomicInt processing_{0};    // 0: libre, 1: procesando
    int frameCount_{0};           // reducir frecuencia del enfoque
    RtspWorker *worker_{nullptr}; // 👈 este es el hilo que decodifica RTSP

private slots:
    void handleVideoFrameChanged(const QVideoFrame &frame);
};

#endif