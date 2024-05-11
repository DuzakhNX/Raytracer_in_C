/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Directional.cpp
*/

#include <Directional.hpp>

using namespace Light;

Directional::Directional(Color color, float brightness, Point3d pos, Vector3d direction) : brightness(brightness), pos(pos), color(color), direction(direction)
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

Color Directional::getLightColor()
{
    return color;
}

Color Directional::getAmbientColor()
{
    return ambientColor;
}

Vector3d Directional::getLightDirection(std::shared_ptr<Vector> vector)
{
    return direction;
}
