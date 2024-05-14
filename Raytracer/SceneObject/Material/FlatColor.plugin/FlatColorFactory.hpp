/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** FlatColorFactory.hpp
*/

#ifndef FLAT_COLOR_FACTORY_H
#define FLAT_COLOR_FACTORY_H
#include <IMaterial.hpp>
#include <IMaterialFactory.hpp>
#include <FlatColor.hpp>
#include <any>
#include <vector>

namespace Material
{
class FlatColorFactory : public Material::IMaterialFactory{
private:
    /* data */
public:
    FlatColorFactory(/* args */);
    ~FlatColorFactory();
    Material::IMaterial *create(std::vector<std::any> source_val) override;
};
}

#endif
