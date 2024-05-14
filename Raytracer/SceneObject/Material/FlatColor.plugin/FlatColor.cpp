/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** FlatColor.cpp
*/

#include <FlatColor.hpp>

Material::FlatColor::FlatColor(/* args */)
{
}

Material::FlatColor::FlatColor(double r, double g, double b, double a)
{
    this->color.r = r;
    this->color.g = g;
    this->color.b = b;
    this->color.a = a;
}

Material::FlatColor::FlatColor(short r, short g, short b, short a)
{
    this->color.r = r / 255;
    this->color.g = g / 255;
    this->color.b = b / 255;
    this->color.a = a / 255;
}

Material::Color Material::FlatColor::getPointColor(Math::Point3d point)
{
    point = 0;
    return color;
}

Material::FlatColor::~FlatColor()
{
}
