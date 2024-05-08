/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ISceneObject.hpp
*/

#ifndef I_SCENE_OBJECT_H
#define I_SCENE_OBJECT_H
#include <Point3d.hpp>

namespace Raytracer
{
class Transform {
    public:
        Math::Point3d position;
        Math::Point3d rotation;
        Math::Point3d scale;
    protected:
    private:
};

class ISceneObject {
    public:
        virtual ~ISceneObject() {};
        Transform transform;

    protected:
    private:
};
}

#endif /* !I_SCENE_OBJECT_H */
