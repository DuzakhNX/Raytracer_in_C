/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ISceneObject.hpp
*/

#ifndef I_SCENE_OBJECT_H
#define I_SCENE_OBJECT_H
#include <SFML/System.hpp>

namespace Raytracer
{
class Transform {
    public:
        sf::Vector3<double> position;
        sf::Vector3<double> rotation;
        sf::Vector3<double> scale;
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
