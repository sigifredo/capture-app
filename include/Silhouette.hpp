#pragma once
#include <QImage>

class Silhouette
{
public:
    // Retorna máscara 8-bit (0 o 255)
    static QImage extractMask(const QImage &frame);
};
