/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Directional.cpp
*/

#include <Directional.hpp>

Light::Directional::Directional()
{
}

Material::Color Light::Directional::getEffect(double dist)
{
    Material::Color emitted_color = material->getPointColor({0, 0, 0});
    Material::Color emitted_light = luminosity * emitted_color;
    return (1 / dist) * emitted_light;
}

bool Light::Directional::illuminates(std::shared_ptr<Math::Point3d>, std::shared_ptr<Math::Point3d>)
{
    return false;
}
