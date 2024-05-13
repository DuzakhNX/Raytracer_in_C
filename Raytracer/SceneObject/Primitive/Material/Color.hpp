/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Color.hpp
*/

#ifndef COLOR_H
#define COLOR_H
#include <SFML/Graphics.hpp>

namespace Material
{
class Color {
private:
    /* data */
public:
    Color(/* args */) {};
    Color(double r, double g, double b, double a)
    {
        this->r = r;
        this->g = g;
        this->b = b;
        this->a = a;
    }
    ~Color() {};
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

    double r = 0;
    double g = 0;
    double b = 0;
    double a = 0;
};
}

inline Material::Color operator*(const double &a, const Material::Color &b)
{
    return Material::Color(b.r * a, b.g * a, b.b * a, b.a * a);
}

#endif
