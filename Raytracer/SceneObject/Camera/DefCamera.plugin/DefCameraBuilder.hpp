/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCameraBuilder.hpp
*/

#ifndef DEF_CAMERA_BUILDER_H
#define DEF_CAMERA_BUILDER_H
#include <ICameraBuilder.hpp>
#include <SFML/System.hpp>
#include <IMath.hpp>
#include <DefCamera.hpp>

namespace Camera {
class DefCameraBuilder : public Camera::ICameraBuilder {
    public:
        DefCameraBuilder();
        ~DefCameraBuilder();
        void setResolution(sf::Vector2u resolution) override;
        void setFov(double _fov) override;
        void setPosition(Math::Point3d pos) override;
        void setRotation(Math::Point3d rot) override;
        Camera::ICamera *getCamera() override;

    protected:
    private:
        Camera::DefCamera defCamera;
};
}

#endif /* !DEF_CAMERA_BUILDER_H */
