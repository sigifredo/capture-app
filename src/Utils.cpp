

// Own
#include <Utils.hpp>

QImage toRGB888(const QVideoFrame &vf)
{
    QVideoFrame frame(vf);

    if (!frame.isValid())
        return {};

    if (!frame.map(QVideoFrame::ReadOnly))
        return {};

    QImage img = frame.toImage();
    frame.unmap();

    if (img.format() != QImage::Format_RGB888)
        img = img.convertToFormat(QImage::Format_RGB888);

    return img;
}
