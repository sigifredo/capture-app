

#ifndef CV_QT_UTILS_HPP
#define CV_QT_UTILS_HPP

// Qt
#include <QImage>

// cv2
#include <opencv2/core.hpp>

/**
 * @brief Conversión segura de cv::Mat (BGR o GRAY) a QImage (RGB/Grayscale).
 *
 */
QImage matToQImage(const cv::Mat &mat);

#endif