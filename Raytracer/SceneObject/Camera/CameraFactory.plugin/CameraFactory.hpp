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
#include <CameraDirector.hpp>

namespace Camera
{
class CameraFactory : public Raytracer::ISceneObjectFactory {
    public:
        CameraFactory();
        ~CameraFactory();
        std::shared_ptr<Raytracer::ISceneObject *>
        create(Parser::IParser *parser, Raytracer::IDlLoader *plugins) override;
    protected:
    private:
};
}

#endif /* !CAMERA_FACTORY_H */
