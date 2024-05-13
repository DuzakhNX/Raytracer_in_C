/*
** EPITECH PROJECT, 2024
** Cone.hpp
** File description:
** Cone.hpp
*/

#ifndef CONE_PRIMITIVE_H
#define CONE_PRIMITIVE_H
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>
#include <Vector.hpp>

using namespace Math;

namespace Primitive
{
    class Cone : public Primitive::IPrimitive
    {
    public:
        double rayon;
        double height;
        Cone(Vector, double, double);
        ~Cone() = default;
        bool collideWith(std::shared_ptr<Vector>, std::shared_ptr<Point3d> hitPos);
        Vector getNormal();
        bool hitBase(std::shared_ptr<Vector>, std::shared_ptr<Point3d>);

    protected:
    private:
    };
}

#endif /* !CONE_PRIMITIVE_H */
