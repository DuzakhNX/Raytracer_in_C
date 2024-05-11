/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** classe Vector
*/

#pragma once
#include <Vector3d.hpp>
#include <Point3d.hpp>

namespace Math
{
    class Vector
    {
    public:
        Point3d origine;
        Vector3d direction;
        Vector() {}

        Vector(const Point3d &origin, const Vector3d &direction) : origine(origin), direction(direction) {}

        Point3d at(double t) const
        {
            return origine + t * direction;
        }

    private:
    };
}
