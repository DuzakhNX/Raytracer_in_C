/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Color.hpp
*/

#ifndef COLOR_H
#define COLOR_H
#include <SFML/Graphics.hpp>
#include <iomanip>

namespace Material
{
class Color {
private:
    /* data */
public:
    Color(/* args */) {};
    Color(double _val)
    {
        this->r = _val;
        this->g = _val;
        this->b = _val;
        this->a = _val;
    }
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
    Material::Color normalize()
    {
        Math::Point3d _colorVect(r, g, b);
        double _mag = _colorVect.length();
        return {r / _mag, g / _mag, b / _mag, a};
    }
    Material::Color neutralmul()
    {
        return {(r == 0 ? 1 : r),
                (g == 0 ? 1 : g),
                (b == 0 ? 1 : b),
                a};
    }
    Material::Color min(double min)
    {
        this->r = std::min(this->r, min);
        this->g = std::min(this->g, min);
        this->b = std::min(this->b, min);
        return *this;
    }
    void denorm(sf::Color& color)
    {
        color.r = r * 255;
        color.g = g * 255;
        color.b = b * 255;
        color.a = a * 255;
    }
    Color& operator=(const double& _other)
    {
        this->r = _other;
        this->g = _other;
        this->b = _other;
        this->a = 1;
        return *this;
    }
    Color& operator=(const Math::Point3d& _other)
    {
        this->r = _other.x;
        this->g = _other.y;
        this->b = _other.z;
        this->a = 1;
        return *this;
    }
    Color &operator+=(const Color &_o)
    {
        r += _o.r;
        g += _o.g;
        b += _o.b;
        a += _o.a;
        return *this;
    }
    Color &operator*=(const Color &_o)
    {
        r *= _o.r;
        g *= _o.g;
        b *= _o.b;
        a *= _o.a;
        return *this;
    }
    Color &operator/=(const Color &_o)
    {
        r /= _o.r;
        g /= _o.g;
        b /= _o.b;
        a /= _o.a;
        return *this;
    }

    double r = 0;
    double g = 0;
    double b = 0;
    double a = 255;
};
}

inline std::ostream& operator<<(std::ostream& out, const Material::Color& color)
{
    return out << std::fixed << std::setprecision(2) << '(' << color.r << ',' << color.g << ',' << color.b << ',' << color.a << ')';
}

inline Material::Color operator*(const double &a, const Material::Color &b)
{
    return Material::Color(b.r * a, b.g * a, b.b * a, b.a * a);
}

inline Material::Color operator*(const Material::Color &a, const Material::Color &b)
{
    return Material::Color(b.r * a.r, b.g * a.g, b.b * a.b, b.a * a.a);
}

inline Material::Color operator/(const Material::Color &a, const double &val)
{
    return Material::Color(a * (1 / val));
}


inline Material::Color operator+(const Material::Color &a, const Material::Color &b)
{
    return Material::Color(b.r + a.r, b.g + a.g, b.b + a.b, b.a + a.a);
}

#endif
