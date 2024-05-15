/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ISceneObject.hpp
*/

#ifndef I_SCENE_OBJECT_H
#define I_SCENE_OBJECT_H
#include <Point3d.hpp>
#include <Vector.hpp>
#include <Vector3d.hpp>
#include <SFML/Graphics.hpp>
#include <Color.hpp>
#include <IMaterial.hpp>

namespace Raytracer
{
class Transform {
    public:
        Math::Point3d position;
        Math::Point3d rotation;
        Math::Point3d scale;
        Vector3d direction;
        Math::Vector normal;
    protected:
    private:
};

class ISceneObject {
    public:
        virtual ~ISceneObject() {};
        Transform transform;
        std::string soType;
        // Camera methods
        virtual void setupRays(sf::Image &_viewport, sf::Vector2u _dim) = 0;
        virtual void renderScene(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy) = 0;
        // Primitives methods
        virtual bool collideWith(std::shared_ptr<Math::Vector>, std::shared_ptr<Math::Point3d>) = 0;
        virtual Math::Vector getNormal(Math::Point3d) = 0;
        virtual Material::Color getPointColor(Math::Point3d) = 0;
        virtual double getSmoothness() = 0;
        // Light methods
        virtual Material::Color getEffect(double dist) = 0;
        virtual bool illuminates(std::shared_ptr<Math::Point3d>, std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>>& _so,
                                 std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>>&) = 0;
        virtual double emissionStrength() = 0;
        virtual Material::Color emissionColor() = 0;

    protected:
    private:
};
}

#endif /* !I_SCENE_OBJECT_H */
