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

namespace Raytracer
{
class ISceneObjectFactory {
    public:
        virtual ~ISceneObjectFactory() {};
        virtual std::unique_ptr<Raytracer::ISceneObject> create(std::vector<std::string> _data) = 0;

    protected:
    private:
};
}

#endif /* !I_SCENE_OBJECT_FACTORY_H */
