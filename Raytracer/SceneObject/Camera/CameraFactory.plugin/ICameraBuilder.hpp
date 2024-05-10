/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ICameraBuilder.hpp
*/

#ifndef I_CAMERA_BUILDER_H
#define I_CAMERA_BUILDER_H
#include <iostream>
#include <vector>
#include <SFML/System.hpp>
#include <IMath.hpp>
#include <ICamera.hpp>

namespace Camera
{
class ICameraBuilder {
    public:
        virtual ~ICameraBuilder() = 0;
        virtual void setResolution(sf::Vector2u resolution) = 0;
        virtual void setFov(double _fov) = 0;
        virtual void setPosition(Math::Point3d pos) = 0;
        virtual void setRotation(Math::Point3d rot) = 0;
        virtual Camera::ICamera *getCamera() = 0;

    protected:
    private:
};
}

#endif /* !I_CAMERA_BUILDER_H */
