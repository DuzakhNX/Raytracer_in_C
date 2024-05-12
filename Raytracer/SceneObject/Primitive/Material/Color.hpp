/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Color.hpp
*/

#ifndef COLOR_H
#define COLOR_H
#include <IMaterial.hpp>
#include <Point3d.hpp>
#include <SFML/Graphics.hpp>

namespace Material
{
class Color {
private:
    /* data */
public:
    Color(/* args */);
    ~Color();
    double r = 0;
    double g = 0;
    double b = 0;
    double a = 0;

    void norm(sf::Color color)
    {
        r = color.r / 255;
        g = color.g / 255;
        b = color.b / 255;
        a = color.a / 255;
    }
    void denorm(sf::Color& color)
    {
        color.r = r * 255;
        color.g = g * 255;
        color.b = b * 255;
        color.a = a * 255;
    }

};
}

#endif
