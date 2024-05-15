/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ambient.hpp
*/

#ifndef AMBIENT_LIGHT_H
#define AMBIENT_LIGHT_H
#include <ILight.hpp>
#include <Color.hpp>
#include <Point3d.hpp>
#include <Vector.hpp>

namespace Light
{
    class Ambient : public ILight
    {
    public:
        Ambient();
        ~Ambient() {};
        Material::Color getEffect(double dist) override;
        bool illuminates(std::shared_ptr<Math::Point3d>, std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>>& _so,
                                 std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>>&) override;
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
        double getSmoothness() override
        {
            return 1.0;
        }
        bool collideWith(std::shared_ptr<Math::Vector>, std::shared_ptr<Math::Point3d>) override
        {
            return false;
        }
        Math::Vector getNormal(Math::Point3d) override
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

#endif /* !AMBIENT_LIGHT_H */
