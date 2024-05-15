/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des builders des cylinders
*/

#pragma once

#include <IPrimitiveBuilder.hpp>
#include <Cylinder.hpp>

namespace Primitive
{
    class CylinderBuilder : public Primitive::IPrimitiveBuilder
    {
    public:
        CylinderBuilder(){};
        void setPosition(Math::Point3d pos) final
        {
            cylinder.transform.position = pos;
        }
        void setGeometry(std::map<std::string, std::any> geo) final
        {
            double x = 0, y = 0, z = 0, ray = 0, height = 0;
            if (geo.find("radius") != geo.end())
            {
                ray = std::any_cast<double>(geo["radius"]);
                cylinder.rayon = ray;
            }
            if (geo.find("height") != geo.end())
            {
                height = std::any_cast<double>(geo["height"]);
                cylinder.height = height;
            }
        }
        void setMaterial(Material::IMaterial *mat) final
        {
            cylinder.material = mat;
            cylinder.emittedColor = mat;
        }
        void setLuminosity(double luminosity) final
        {
            cylinder.luminosity = luminosity;
        }
        Primitive::IPrimitive *getPrimitive() final
        {
            Primitive::Cylinder *ptr = nullptr;

            ptr = new Cylinder(cylinder);
            return ptr;
        }


    protected:
    private:
        Primitive::Cylinder cylinder;
    };
}

extern "C"
{
    Primitive::IPrimitiveBuilder *get_Builder()
    {
        return new Primitive::CylinderBuilder;
    }
}
