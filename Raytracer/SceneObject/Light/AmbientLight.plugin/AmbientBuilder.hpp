/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** AmbientBuilder.hpp
*/

#ifndef AMBIENT_LIGHT_BUILDER_H
#define AMBIENT_LIGHT_BUILDER_H
#include <iostream>
#include <vector>
#include <Point3d.hpp>
#include <ILight.hpp>
#include <ILightBuilder.hpp>
#include <Ambient.hpp>

namespace Light
{
class AmbientBuilder : public Light::ILightBuilder {
    public:
        AmbientBuilder() {};
        ~AmbientBuilder() {};
        void setPosition(Math::Point3d pos) override;
        void setLuminosity(double luminosity) override;
        void setMaterial(Material::IMaterial *material) override;
        Light::ILight *getLight() override;

    protected:
    private:
        Light::Ambient ambientLight;
};
}

#endif /* !I_LIGHT_BUILDER_H */
