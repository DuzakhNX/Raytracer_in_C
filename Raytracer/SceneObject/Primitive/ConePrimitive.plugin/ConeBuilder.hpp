/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des builders des cones
*/

#pragma once

#include <IPrimitiveBuilder.hpp>
#include <Cone.hpp>

namespace Primitive
{
    class ConeBuilder : public Primitive::IPrimitiveBuilder
    {
    public:
        ConeBuilder(){};
        void setPosition(Math::Point3d pos) final
        {
            cone.transform.position = pos;
        }
        void setGeometry(std::map<std::string, std::any> geo) final
        {
            double x = 0, y = 0, z = 0, ray = 0, height = 0;
            if (geo.find("radius") != geo.end())
            {
                ray = std::any_cast<double>(geo["radius"]);
                cone.rayon = ray;
            }
            if (geo.find("height") != geo.end())
            {
                height = std::any_cast<double>(geo["height"]);
                cone.height = height;
            }
            if (geo.find("luminosity") != geo.end())
            {
                setLuminosity(std::any_cast<double>(geo["luminosity"]));
            }
            if (geo.find("smoothness") != geo.end())
            {
                setSmoothness(std::any_cast<double>(geo["smoothness"]));
            }
        }
        void setMaterial(Material::IMaterial *mat) final
        {
            cone.material = mat;
            cone.emittedColor = mat;
        }
        void setLuminosity(double luminosity) final
        {
            cone.luminosity = luminosity;
        }
        void setSmoothness(double smoothness) final
        {
            cone.smoothness = smoothness;
        }
        Primitive::IPrimitive *getPrimitive() final
        {
            Primitive::Cone *ptr = nullptr;

            ptr = new Cone(cone);
            return ptr;
        }

    protected:
    private:
        Primitive::Cone cone;
    };
}
