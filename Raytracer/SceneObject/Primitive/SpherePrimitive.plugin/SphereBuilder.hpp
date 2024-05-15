/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des builders de la sphere
*/

#pragma once
#include <Sphere.hpp>
#include <IPrimitiveBuilder.hpp>

namespace Primitive
{
    class SphereBuilder : public Primitive::IPrimitiveBuilder
    {
    public:
        SphereBuilder(){};
        void setPosition(Math::Point3d pos) final
        {
            sphere.transform.position = pos;
        }
        void setGeometry(std::map<std::string, std::any> geo) final
        {
            double x = 0, y = 0, z = 0, ray = 0;
            if (geo.find("radius") != geo.end())
            {
                ray = std::any_cast<double>(geo["radius"]);
                sphere.rayon = ray;
            }
            if (geo.find("x") != geo.end())
            {
                x = std::any_cast<double>(geo["x"]);
            }
            if (geo.find("y") != geo.end())
            {
                y = std::any_cast<double>(geo["y"]);
            }
            if (geo.find("z") != geo.end())
            {
                z = std::any_cast<double>(geo["z"]);
            }
            if (geo.find("radius") != geo.end())
            {
                sphere.rayon = ray;
            }
            if (geo.find("luminosity") != geo.end())
            {
                setLuminosity(std::any_cast<double>(geo["luminosity"]));
            }
            if (geo.find("smoothness") != geo.end())
            {
                setSmoothness(std::any_cast<double>(geo["smoothness"]));
            }
            sphere.transform.direction = Point3d(x + ray, y, z);
        }
        void setMaterial(Material::IMaterial *mat) final
        {
            sphere.material = mat;
            sphere.emittedColor = mat;
        }
        void setLuminosity(double luminosity) final
        {
            sphere.luminosity = luminosity;
        }
        void setSmoothness(double smoothness) final
        {
            sphere.smoothness = smoothness;
        }
        Primitive::IPrimitive *getPrimitive() final
        {
            Primitive::Sphere *ptr = nullptr;

            ptr = new Sphere(sphere);
            return ptr;
        }


    protected:
    private:
        Primitive::Sphere sphere;
    };
}
