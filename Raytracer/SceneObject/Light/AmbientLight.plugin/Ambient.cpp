/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ambient.cpp
*/

#include "Ambient.hpp"

using namespace Light;

Ambient::Ambient(Color color, float brightness, Point3d pos) : brightness(brightness), pos(pos), color(color)
{
    if (brightness > 1) {
        brightness = 1;
    } else if (brightness < 0) {
        brightness = 0;
    }
    ambientColor.r = (color.r * brightness) / 255;
    ambientColor.g = (color.g * brightness) / 255;
    ambientColor.b = (color.b * brightness) / 255;
}

Color Ambient::getLightColor()
{
    return color;
}

Color Ambient::getAmbientColor()
{
    return ambientColor;
}

Vector3d Ambient::getLightDirection(std::shared_ptr<Vector> vector)
{
    return vector->direction;
}
