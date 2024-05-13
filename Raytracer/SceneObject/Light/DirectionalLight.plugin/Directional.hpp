/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Directional.hpp
*/

#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H
#include <ILight.hpp>

namespace Light
{
    class Directional : public ILight {
    public:
        Directional();
        ~Directional() {};
        Material::Color getEffect(double dist) override;
        bool illuminates(std::shared_ptr<Math::Point3d>, std::shared_ptr<Math::Point3d>) override;
        // Camera methods
        void setupRays(sf::Image &_viewport, sf::Vector2u _dim) override
        {
            return ;
        }
        void renderScene(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy) override
        {
            return ;
        }
        // Primitives methods
        bool collideWith(std::shared_ptr<Math::Vector>, std::shared_ptr<Math::Point3d>) override
        {
            return false;
        }
        Math::Vector getNormal() override
        {
            return Math::Vector();
        }
        double emissionStrength() override
        {
            return luminosity;
        }
        Material::Color emissionColor() override
        {
            return material->getPointColor({0, 0, 0});
        }
        Material::Color getPointColor(Math::Point3d point) override
        {
            return material->getPointColor(point);
        }

    protected:
    private:
    };
}

#endif /* !DIRECTIONAL_LIGHT_H */
