/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** FlatColor.hpp
*/

#ifndef FLAT_COLOR_H
#define FLAT_COLOR_H
#include <IMaterial.hpp>
#include <Point3d.hpp>
#include <Color.hpp>

namespace Material
{
class FlatColor : public Material::IMaterial {
private:
    /* data */
public:
    FlatColor(/* args */);
    FlatColor(double r, double g, double b, double a);
    FlatColor(short r, short g, short b, short a);
    ~FlatColor();
    Material::Color getPointColor(Math::Point3d point) override;

    Material::Color color;
};
}

#endif
