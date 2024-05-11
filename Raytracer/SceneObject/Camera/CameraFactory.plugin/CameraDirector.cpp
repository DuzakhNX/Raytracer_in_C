/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** CameraDirector.cpp
*/

#include <CameraDirector.hpp>

Camera::CameraDirector::CameraDirector()
{
}

void Camera::CameraDirector::assignCameraBuilder(std::shared_ptr<ICameraBuilder *> _builder)
{
    m_builder = _builder;
}

void Camera::CameraDirector::buildCamera(Parser::IParser *parser)
{
    std::cout << "Building Camera: START" << std::endl;
    (*m_builder.get())->setResolution(parser->getDim2d("resolution"));
    (*m_builder.get())->setPosition(parser->getPosition("position"));
    (*m_builder.get())->setRotation(parser->getRotation("rotation"));
    (*m_builder.get())->setFov(parser->getDouble("fieldOfView"));
    std::cout << "Building Camera: DONE" << std::endl;
}

void Camera::CameraDirector::freeCameraBuilder()
{
    ;
}

Camera::CameraDirector::~CameraDirector()
{
}
