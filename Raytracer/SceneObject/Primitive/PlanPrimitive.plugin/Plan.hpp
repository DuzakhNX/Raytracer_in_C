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
#include <Vector.hpp>

using namespace Math;

namespace Primitive
{
    class Plan : public Primitive::IPrimitive
    {
    public:
        Plan() {}
        Plan(Vector);
        ~Plan() = default;
        bool collideWith(std::shared_ptr<Vector>, std::shared_ptr<Point3d> hitPos);
        Vector getNormal();

    protected:
    private:
    };
}

#endif /* !PLAN_PRIMITIVE_H */
