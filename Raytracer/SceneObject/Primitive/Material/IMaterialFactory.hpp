/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IMaterialFactory.hpp
*/

#ifndef I_MATERIAL_FACTORY_H
#define I_MATERIAL_FACTORY_H
#include <IMaterial.hpp>
#include <any>

namespace Material
{
class IMaterialFactory
{
private:
    /* data */
public:
    virtual ~IMaterialFactory() = 0;
    virtual Material::IMaterial *create(std::vector<std::any> source_val) = 0;
};
}

#endif
