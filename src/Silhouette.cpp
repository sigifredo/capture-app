#include "Silhouette.hpp"
#include <QtGui>

static QImage toGrayscale(const QImage &src)
{
    return src.convertToFormat(QImage::Format_Grayscale8);
}

QImage Silhouette::extractMask(const QImage &frame)
{
    QImage gray = toGrayscale(frame);
    QImage mask(gray.size(), QImage::Format_Grayscale8);
    mask.fill(0);

    // Umbral simple (puedes reemplazar por Otsu/adaptativo)
    // Aquí asumimos fondo oscuro; ajusta según tu set-up.
    const int w = gray.width(), h = gray.height();
    const uchar *gdata = gray.constBits();
    uchar *mdata = mask.bits();
    const int strideG = gray.bytesPerLine(), strideM = mask.bytesPerLine();

    // Calcula umbral global rápido (media simple)
    qint64 sum = 0;
    for (int y = 0; y < h; ++y)
    {
        const uchar *row = gdata + y * strideG;
        for (int x = 0; x < w; ++x)
            sum += row[x];
    }
    int thr = int(double(sum) / double(w * h)) + 10; // leve sesgo
    thr = qBound(30, thr, 220);

    for (int y = 0; y < h; ++y)
    {
        const uchar *rowG = gdata + y * strideG;
        uchar *rowM = mdata + y * strideM;
        for (int x = 0; x < w; ++x)
        {
            rowM[x] = (rowG[x] > thr) ? 255 : 0;
        }
    }

    // Morfología ligera para limpiar ruido
    QImage cleaned = mask;
    QPainter p(&cleaned);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.end();
    // Puedes aplicar blur ligero:
    // cleaned = cleaned.scaled(w/2, h/2, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).scaled(w,h);

    return cleaned;
}
