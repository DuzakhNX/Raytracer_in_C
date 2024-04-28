/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** CameraFactory.cpp
*/

#ifndef CAMERA_FACTORY_H
#define CAMERA_FACTORY_H
#include <iostream>
#include <vector>
#include <memory>
#include <ISceneObjectFactory.hpp>

namespace Camera
{
class CameraFactory : public Raytracer::ISceneObjectFactory {
    public:
        CameraFactory();
        ~CameraFactory();
        std::unique_ptr<Raytracer::ISceneObject> create(std::vector<std::string> _data) {};

    protected:
    private:
};
}

#endif /* !CAMERA_FACTORY_H */
