/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** AmbientBuilder.hpp
*/

#include <AmbientBuilder.hpp>

void Light::AmbientBuilder::setPosition(Math::Point3d pos)
{
    ambientLight.transform.position = pos;
}

void Light::AmbientBuilder::setLuminosity(double luminosity)
{
    if (luminosity < 0) {
        luminosity = 0;
    }
    if (luminosity > 1) {
        luminosity = 1;
    }
    ambientLight.luminosity = luminosity;
}

void Light::AmbientBuilder::setMaterial(Material::IMaterial *material)
{
    ambientLight.material = material;
}

Light::ILight *Light::AmbientBuilder::getLight()
{
    Light::ILight *ptr = nullptr;

    ptr = new Ambient(ambientLight);
    return ptr;
}

extern "C" {
Light::ILightBuilder *get_Builder()
{
    return new Light::AmbientBuilder;
}
}
