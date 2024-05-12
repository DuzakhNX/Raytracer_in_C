/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IPrimitive.hpp
*/

#ifndef I_PRIMITIVE_H
#define I_PRIMITIVE_H
#include <ISceneObject.hpp>
#include <Point3d.hpp>
#include <Vector.hpp>
#include <memory>
using namespace Math;

namespace Primitive
{
class IPrimitive : public Raytracer::ISceneObject {
    public:
        virtual ~IPrimitive() {};
        //Raytracer::Material material;
        virtual Point3d *collideWith(std::shared_ptr<Vector>, std::shared_ptr<Point3d>) = 0;
        virtual Vector getNormal() = 0;
        bool primitiveCollision(Math::Vector photon_dir, std::shared_ptr<Math::Point3d> hitPos)
        {
            std::shared_ptr<Vector> phdir_ptr(&photon_dir);
            return (collideWith(phdir_ptr, hitPos) ? true : false);
        }

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_H */
