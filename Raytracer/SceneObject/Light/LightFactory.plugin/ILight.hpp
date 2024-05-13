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
#include <Color.hpp>
#include <IMaterial.hpp>

namespace Light
{
class ILight : public Raytracer::ISceneObject {
    public:
        virtual ~ILight(){};
        virtual Material::Color getEffect(double dist) = 0;
    
        double luminosity;
        Material::IMaterial *material;

    protected:
    private:
};
}

#endif /* !I_LIGHT_H */
