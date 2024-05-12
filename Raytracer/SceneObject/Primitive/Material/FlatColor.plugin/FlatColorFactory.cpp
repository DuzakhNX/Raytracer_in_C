/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** FlatColorFactory.hpp
*/

#include <FlatColorFactory.hpp>

Material::FlatColorFactory::FlatColorFactory(/* args */)
{
}

Material::IMaterial *Material::FlatColorFactory::create(std::vector<std::any> source_val)
{
    short r = std::any_cast<short>(source_val[0]);
    short g = std::any_cast<short>(source_val[1]);
    short b = std::any_cast<short>(source_val[2]);
    short a = 255;

    return new Material::FlatColor(r, g, b, a);
}

Material::FlatColorFactory::~FlatColorFactory()
{
}

extern "C" Material::IMaterialFactory *get_MaterialFactory()
{
    return new Material::FlatColorFactory;
}
