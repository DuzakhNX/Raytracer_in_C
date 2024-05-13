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
    double r = std::any_cast<double>(source_val[0]) / 255;
    double g = std::any_cast<double>(source_val[1]) / 255;
    double b = std::any_cast<double>(source_val[2]) / 255;
    double a = std::any_cast<double>(source_val[3]) / 255;

    return new Material::FlatColor(r, g, b, a);
}

Material::FlatColorFactory::~FlatColorFactory()
{
}

extern "C" Material::IMaterialFactory *get_MaterialFactory()
{
    return new Material::FlatColorFactory;
}
