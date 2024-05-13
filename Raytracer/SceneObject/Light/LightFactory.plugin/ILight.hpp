/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ILight.hpp
*/

#ifndef I_LIGHT_H
#define I_LIGHT_H
#include <ISceneObject.hpp>
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>
#include <Vector.hpp>

namespace Light
{
    class ILight : public Raytracer::ISceneObject
    {
    public:
        virtual ~ILight(){};
        ;

    protected:
    private:
    };
}

#endif /* !I_LIGHT_H */
