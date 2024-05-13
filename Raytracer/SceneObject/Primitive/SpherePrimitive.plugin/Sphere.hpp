/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion de la sphere
*/

#pragma once
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>
#include <Vector.hpp>

using namespace Math;

namespace Primitive
{
    class Sphere : public Primitive::IPrimitive
    {
    public:
        double rayon;
        Sphere() {};
        Sphere(Vector, double);
        ~Sphere() = default;
        bool collideWith(std::shared_ptr<Vector>, std::shared_ptr<Point3d> hitPos);
        Vector getNormal();

    protected:
    private:
    };
}
