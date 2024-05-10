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
    parser->getPluginName();
    std::cout << "CameraDirector using builder to builder Camera" << std::endl;
}

void Camera::CameraDirector::freeCameraBuilder()
{
    ;
}

Camera::CameraDirector::~CameraDirector()
{
}
