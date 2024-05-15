/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des cylindres
*/

#pragma once
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>
#include <Vector.hpp>

using namespace Math;

namespace Primitive
{
    class Cylinder : public Primitive::IPrimitive
    {
    public:
        double rayon;
        double height;
        Cylinder() {}
        Cylinder(Vector, double, double);
        ~Cylinder() = default;
        bool collideWith(std::shared_ptr<Vector>, std::shared_ptr<Point3d> hitPos);
        Vector getNormal(Point3d);
        void setupRays(sf::Image &_viewport, sf::Vector2u _dim) override
        {
            return;
        }
        void renderScene(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject *>> m_hierarchy) override
        {
            return;
        }
        Material::Color getPointColor(Math::Point3d point) override
        {
            if (luminosity <= 0)
            {
                return material->getPointColor(point);
            }
            else
            {
                return Material::Color(0);
            }
        }
        double getSmoothness() override
        {
            if (luminosity > 0) {
                return 1.0;
            }
            return smoothness;
        }
        Material::Color getEffect(double dist) override
        {
            Material::Color emitted_color = emissionColor();
            std::cout << "getEffect: " << emitted_color << std::endl;
            Material::Color emitted_light = ((rayon / dist) * luminosity) * emitted_color;
            return emitted_light;
        }
        bool illuminates(std::shared_ptr<Math::Point3d> pho_o, std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject *>> &_so,
                         std::map<std::string, std::shared_ptr<Raytracer::ISceneObject *>> &_SOs) override
        {
            if (luminosity == 0)
            {
                return false;
            }
            Math::Vector pho_to_light(*pho_o, (*_so.second)->transform.position - *pho_o);
            Raytracer::ISceneObject *so = nullptr;
            bool didHit;
            double newDist = 0;
            std::shared_ptr<Math::Point3d> _hitPoint(new Math::Point3d());
            std::shared_ptr<Math::Vector> photonDir(new Math::Vector(pho_to_light));

            double dist = pho_to_light.direction.length();
            std::string hitSO = _so.first;
            for (auto curSO : _SOs)
            {
                so = (*curSO.second.get());
                Math::Point3d photon_to_o_so((*_so.second)->transform.position - *pho_o);
                if (dot(pho_to_light.direction, photon_to_o_so) < 0)
                {
                    continue;
                }
                if (so->soType == "Primitive")
                {
                    didHit = so->collideWith(photonDir, _hitPoint);
                    if (didHit && (newDist = (*_hitPoint - *pho_o).length()) < dist)
                    {
                        dist = newDist;
                        hitSO = curSO.first;
                    }
                }
            }
            if (hitSO == _so.first)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        double emissionStrength() override
        {
            return luminosity;
        }
        Material::Color emissionColor() override
        {
            return emittedColor->getPointColor({0, 0, 0});
        }

    protected:
    private:
    };
}
