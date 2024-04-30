/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IPrimitive.hpp
*/

#ifndef I_PRIMITIVE_H
#define I_PRIMITIVE_H
#include <ISceneObject.hpp>

namespace Primitive
{
class IPrimitive : public Raytracer::ISceneObject {
    public:
        virtual ~IPrimitive() {};
        //Raytracer::Material material;

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_H */
