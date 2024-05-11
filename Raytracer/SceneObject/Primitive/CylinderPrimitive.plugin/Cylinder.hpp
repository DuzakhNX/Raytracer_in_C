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
        Cylinder(Vector, double, double);
        ~Cylinder() = default;
        Point3d *collideWith(std::shared_ptr<Vector>);
        Vector getNormal();

    protected:
    private:
    };
}
