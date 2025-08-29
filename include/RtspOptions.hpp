

#ifndef RTSPOPTIONS_HPP
#define RTSPOPTIONS_HPP

#include <chrono>
#include <QString>

/**
 * @brief Opciones de conexión/decodificación para RTSP.
 */
struct RtspOptions
{
    int openTimeoutMs = 8000;          ///< timeout al abrir (ms)
    int readTimeoutMs = 4000;          ///< timeout por frame (ms)
    bool reconnect = true;             ///< reconectar ante fallos
    int maxReconnectAttempts = -1;     ///< -1 = infinito, 0 = no reconectar
    int reconnectBackoffMs = 1000;     ///< backoff inicial
    bool dropLateFrames = true;        ///< si la UI se atrasa, descartar frames
    bool preferHardwareDecode = false; ///< sólo aplicado si OpenCV/GStreamer soporta
    QString ffmpegExtraOptions;        ///< opciones extra (avformat/ffmpeg)
};

#endif