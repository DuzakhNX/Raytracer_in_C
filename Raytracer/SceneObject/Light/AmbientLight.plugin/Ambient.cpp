/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ambient.cpp
*/

#include "Ambient.hpp"

Light::Ambient::Ambient()
{
}

Material::Color Light::Ambient::getEffect(double dist)
{
    dist++;
    Material::Color emitted_color = material->getPointColor({0, 0, 0});
    Material::Color emitted_light = luminosity * emitted_color;
    return emitted_light;
}

bool Light::Ambient::illuminates(std::shared_ptr<Math::Point3d>, std::shared_ptr<Math::Point3d>)
{
    return true;
}

extern "C" std::string get_SOType()
{
    return "Light";
}
