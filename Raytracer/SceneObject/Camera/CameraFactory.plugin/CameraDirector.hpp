/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** CameraDirector.hpp
*/

#ifndef CAMERA_DIRECTOR_H
#define CAMERA_DIRECTOR_H
#include <iostream>
#include <vector>
#include <memory>
#include <ICameraBuilder.hpp>
#include <ICamera.hpp>
#include <IParser.hpp>

namespace Camera
{
class CameraDirector {
    public:
        CameraDirector();
        ~CameraDirector();
        void assignCameraBuilder(std::shared_ptr<ICameraBuilder *> _builder);
        void buildCamera(Parser::IParser *parser);
        void freeCameraBuilder();

    protected:
    private:
        std::shared_ptr<Camera::ICameraBuilder *> m_builder;
};
}

#endif /* !CAMERA_DIRECTOR */
