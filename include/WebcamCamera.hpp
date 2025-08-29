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

#pragma once
#include "ICamera.h"
#include <QList>

class QCamera;
class QCameraDevice;
class QMediaCaptureSession;
class QVideoSink;

class WebcamCamera : public ICamera
{
    Q_OBJECT
public:
    explicit WebcamCamera(QObject *parent = nullptr);
    ~WebcamCamera() override;

    bool start(int deviceIndex = 0) override;
    void stop() override;
    CameraCaps capabilities() const override;
    QString deviceName(int deviceIndex) const override;
    int deviceCount() const override;

private slots:
    void onVideoFrameChanged(const QVideoFrame &frame);

private:
    QList<QCameraDevice> devices_;
    QCamera *camera_{nullptr};
    QMediaCaptureSession *session_{nullptr};
    QVideoSink *sink_{nullptr};
};