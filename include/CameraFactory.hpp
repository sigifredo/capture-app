

#ifndef CAMERAFACTORY_HPP
#define CAMERAFACTORY_HPP

// Own
#include <ICamera.hpp>

// std
#include <memory>

// Qt
#include <QString>

/**
 * @brief Fábrica simple para instanciar cámaras por esquema.
 *
 */
struct CameraFactory
{
    static std::unique_ptr<ICamera> create(const QString &uri, QObject *parent = nullptr);
};

#endif