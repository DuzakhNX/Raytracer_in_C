/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ILightBuilder.hpp
*/

#ifndef I_LIGHT_BUILDER_H
#define I_LIGHT_BUILDER_H
#include <iostream>
#include <vector>
#include <Point3d.hpp>
#include <ILight.hpp>

namespace Light
{
class ILightBuilder {
    public:
        virtual ~ILightBuilder() {};
        virtual void setPosition(Math::Point3d pos) = 0;
        virtual void setLuminosity(double luminosity) = 0;
        virtual void setMaterial(Material::IMaterial *material) = 0;
        virtual Light::ILight *getLight() = 0;

    protected:
    private:
};
}

#endif /* !I_LIGHT_BUILDER_H */
