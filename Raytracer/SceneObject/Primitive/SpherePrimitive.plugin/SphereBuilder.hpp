/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des builders de la sphere
*/

#pragma once
#include <IPrimitiveBuilder.hpp>
#include <Sphere.hpp>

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
        void setGeometry(std::map<std::string, std::any>) final
        {
        }
        void setMaterial(Material::IMaterial *mat) final
        {
            sphere.material = mat;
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

extern "C"
{
    Primitive::IPrimitiveBuilder *get_Builder()
    {
        return new Primitive::SphereBuilder;
    }
}
