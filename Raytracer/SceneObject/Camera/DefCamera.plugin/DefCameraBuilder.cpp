/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCameraBuilder.cpp
*/

#include "DefCameraBuilder.hpp"

Camera::DefCameraBuilder::DefCameraBuilder()
{
}

void Camera::DefCameraBuilder::setResolution(sf::Vector2u resolution)
{
    defCamera.m_res = resolution;
}
void Camera::DefCameraBuilder::setFov(double _fov)
{
    defCamera.m_fov = _fov;
}
void Camera::DefCameraBuilder::setPosition(Math::Point3d pos)
{
    defCamera.transform.position = pos;
}
void Camera::DefCameraBuilder::setRotation(Math::Point3d rot)
{
    defCamera.transform.rotation = rot;
}
Camera::ICamera *Camera::DefCameraBuilder::getCamera()
{
    Camera::ICamera *ptr = nullptr;

    ptr = new DefCamera(defCamera);
    return ptr;
}

Camera::DefCameraBuilder::~DefCameraBuilder()
{
}

extern "C" {
Camera::ICameraBuilder *get_Builder()
{
   return new Camera::DefCameraBuilder;
}
}
