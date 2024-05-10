/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plan.hpp
*/

#ifndef PLAN_PRIMITIVE_H
#define PLAN_PRIMITIVE_H
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>

using namespace Math;

namespace Primitive
{
    class Plan : public Primitive::IPrimitive
    {
    public:
        Plan(Point3d, Vector3d);
        Point3d *collideWith(std::shared_ptr<Vector3d>);
        Vector3d getNormal();

    protected:
    private:
    };
}

#endif /* !PLAN_PRIMITIVE_H */
