/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ISceneObjectFactory.hpp
*/

#ifndef I_SCENE_OBJECT_FACTORY_H
#define I_SCENE_OBJECT_FACTORY_H
#include <ISceneObject.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <IParser.hpp>

namespace Raytracer
{
class ISceneObjectFactory {
    public:
        virtual ~ISceneObjectFactory() {};
        virtual std::shared_ptr<Raytracer::ISceneObject *>
        create(Parser::IParser *parser, Raytracer::IDlLoader *plugins) = 0;

    protected:
    private:
};
}

#endif /* !I_SCENE_OBJECT_FACTORY_H */
