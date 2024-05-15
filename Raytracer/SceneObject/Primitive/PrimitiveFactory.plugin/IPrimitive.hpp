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
        Material::IMaterial *material;
        Material::IMaterial *emittedColor;
        double luminosity = 0;
        double smoothness = 0;

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_H */
