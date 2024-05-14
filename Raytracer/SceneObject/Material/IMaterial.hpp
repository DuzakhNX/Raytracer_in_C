/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IMaterial.hpp
*/

#ifndef I_MATERIAL_H
#define I_MATERIAL_H
#include <Point3d.hpp>
#include <Color.hpp>

namespace Material
{
class IMaterial
{
private:
    /* data */
public:
    virtual ~IMaterial() {};
    virtual Material::Color getPointColor(Math::Point3d point) = 0;
};
}

#endif
