

// Own
#include <cv_qt_utils.hpp>

// cv2
#include <opencv2/imgproc.hpp>

QImage matToQImage(const cv::Mat &mat)
{
    if (mat.empty())
        return {};

    switch (mat.type())
    {
    case CV_8UC1:
    {
        QImage img(mat.cols, mat.rows, QImage::Format_Grayscale8);
        std::memcpy(img.bits(), mat.data, static_cast<size_t>(mat.rows * mat.step));
        return img;
    }
    case CV_8UC3:
    {
        QImage img(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_BGR888);
        return img.convertToFormat(QImage::Format_RGB888);
    }
    case CV_8UC4:
    {
        QImage img(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_ARGB32);
        return img;
    }
    default:
        // Conversión genérica a 8UC3
        cv::Mat tmp;
        mat.convertTo(tmp, CV_8U);
        cv::cvtColor(tmp, tmp, cv::COLOR_BGR2RGB);
        QImage img(tmp.data, tmp.cols, tmp.rows, static_cast<int>(tmp.step), QImage::Format_RGB888);
        return img.copy();
    }
}