

// Own
#include <Silhouette.hpp>

// Qt
#include <QtGui>

static QImage toGrayscale(const QImage &src)
{
    return src.convertToFormat(QImage::Format_Grayscale8);
}

QImage Silhouette::extractMask(const QImage &frame, MaskPolarity polarity)
{
    QImage gray = toGrayscale(frame);
    QImage mask(gray.size(), QImage::Format_Grayscale8);
    const int w = gray.width(), h = gray.height();
    const uchar *gdata = gray.constBits();
    uchar *mdata = mask.bits();
    const int strideG = gray.bytesPerLine(), strideM = mask.bytesPerLine();

    mask.fill(0);

    // Umbral global rápido (media + sesgo)
    qint64 sum = 0;

    for (int y = 0; y < h; ++y)
    {
        const uchar *row = gdata + y * strideG;

        for (int x = 0; x < w; ++x)
            sum += row[x];
    }

    int thr = int(double(sum) / double(w * h)) + 10;
    thr = qBound(30, thr, 220);

    // Escribe la máscara con la polaridad deseada
    const bool foregroundWhite = (polarity == MaskPolarity::ForegroundWhite);

    for (int y = 0; y < h; ++y)
    {
        const uchar *rowG = gdata + y * strideG;
        uchar *rowM = mdata + y * strideM;

        for (int x = 0; x < w; ++x)
        {
            const bool isFg = (rowG[x] > thr);
            rowM[x] = (foregroundWhite ? (isFg ? 255 : 0) : (isFg ? 0 : 255));
        }
    }

    return mask;
}

QImage Silhouette::invertMask(const QImage &mask)
{
    QImage out = mask.convertToFormat(QImage::Format_Grayscale8);

    for (int y = 0; y < out.height(); ++y)
    {
        uchar *row = out.scanLine(y);

        for (int x = 0; x < out.width(); ++x)
        {
            row[x] = 255 - row[x]; // invierte 0↔255 (y cualquier gris intermedio)
        }
    }

    return out;
}
