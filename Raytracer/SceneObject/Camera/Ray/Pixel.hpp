/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Pixel.hpp
*/

#ifndef PIXEL_H
#define PIXEL_H
#include <Point3d.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

class Pixel {
    public:
        Pixel() {};
        Pixel(int x, int y)
        {
            pos.x = x;
            pos.y = y;
        }
        ~Pixel() {};
        sf::Vector2u pos;
        sf::Color color;

    protected:
    private:
};

#endif /* !PIXEL_H */
