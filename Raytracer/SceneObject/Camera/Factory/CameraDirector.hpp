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

namespace Camera
{
class CameraDirector {
    public:
        CameraDirector();
        ~CameraDirector();
        void assignCameraBuilder(std::unique_ptr<ICameraBuilder> _builder) {};
        void buildCamera(std::vector<std::string> _data) {};
        void freeCameraBuilder() {};

    protected:
    private:
        std::unique_ptr<ICameraBuilder> m_builder;
};
}

#endif /* !CAMERA_DIRECTOR */
