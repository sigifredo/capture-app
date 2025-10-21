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

// Own
#include <RTSPWidget.hpp>
#include <Version.hpp>

// Qt
#include <QApplication>
#include <QFile>
#include <QScreen>

// std
#include <iostream>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    RTSPWidget rtspw;
    rtspw.setWindowTitle("RTSP Widget" PROJECT_VERSION);
    rtspw.setWindowFlags(rtspw.windowFlags() | Qt::WindowStaysOnTopHint);
    rtspw.show();

    return app.exec();
}
