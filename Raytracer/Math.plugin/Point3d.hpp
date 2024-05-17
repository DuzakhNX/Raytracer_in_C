/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Math::Point3d.hpp
*/

#ifndef POINT3D_H
#define POINT3D_H

#include <cmath>
#include <iostream>
#include <cstdlib>
#include <limits>
#include <memory>

namespace Math {

const double pi = 3.1415926535897932385;

class Point3d
{
public:
    double x = 0;
    double y = 0;
    double z = 0;

    Point3d() {};
    Point3d(double x, double y, double z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
    Point3d(double _d)
    {
        this->x = _d;
        this->y = _d;
        this->z = _d;
    }
    ~Point3d() {};

    Math::Point3d &operator=(const Math::Point3d& _other)
    {
        x = _other.x;
        y = _other.y;
        z = _other.z;
        return *this;
    }

    Math::Point3d &operator=(const double& _other)
    {
        x = _other;
        y = _other;
        z = _other;
        return *this;
    }

    Math::Point3d &operator+=(const Math::Point3d &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    Math::Point3d &operator*=(double t)
    {
        x *= t;
        y *= t;
        z *= t;
        return *this;
    }

    Math::Point3d &operator/=(double t)
    {
        return *this *= 1 / t;
    }

    double length() const
    {
        return sqrt(length_squared());
    }

    double length_squared() const
    {
        return x * x + y * y + z * z;
    }
    Math::Point3d normalize()
    {
        double _mag = length();
        return {x / _mag, y / _mag, x / _mag};
    }
    static const Point3d forward;
    static const Point3d backward;
    static const Point3d right;
    static const Point3d left;
    static const Point3d up;
    static const Point3d down;

protected:
private:
};
}

inline const Math::Point3d Math::Point3d::forward(0, 0, 1);
inline const Math::Point3d Math::Point3d::backward(0, 0, -1);
inline const Math::Point3d Math::Point3d::right(1, 0, 0);
inline const Math::Point3d Math::Point3d::left(-1, 0, 0);
inline const Math::Point3d Math::Point3d::up(0, 1, 0);
inline const Math::Point3d Math::Point3d::down(0, -1, 0);

inline std::ostream &operator<<(std::ostream &out, const Math::Point3d &v)
{
    return out << '(' << v.x << ',' << v.y << ',' << v.z << ')';
}

inline Math::Point3d operator+(const Math::Point3d &u, const Math::Point3d &v)
{
    return Math::Point3d(u.x + v.x, u.y + v.y, u.z + v.z);
}

inline Math::Point3d operator-(const Math::Point3d &u, const Math::Point3d &v)
{
    return Math::Point3d(u.x - v.x, u.y - v.y, u.z - v.z);
}

inline Math::Point3d operator*(const Math::Point3d &u, const Math::Point3d &v)
{
    return Math::Point3d(u.x * v.x, u.y * v.y, u.z * v.z);
}

inline Math::Point3d operator*(double t, const Math::Point3d &v)
{
    return Math::Point3d(t * v.x, t * v.y, t * v.z);
}

inline Math::Point3d operator*(const Math::Point3d &u, double t)
{
    return t * u;
}

inline Math::Point3d operator/(const Math::Point3d &u, double t)
{
    return (1 / t) * u;
}

inline double dot(const Math::Point3d &u, const Math::Point3d &v)
{
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

inline Math::Point3d cross(const Math::Point3d &u, const Math::Point3d &v)
{
    return Math::Point3d(u.y * v.z - u.z * v.y,
                   u.z * v.x - u.x * v.z,
                   u.x * v.y - u.y * v.x);
}

inline Math::Point3d unit_vector(const Math::Point3d &u)
{
    return u / u.length();
}

inline bool operator<(const Math::Point3d &u, const Math::Point3d &v)
{
    return (u.x < v.x) &&
           (u.y < v.x) &&
           (u.x < v.x);
}

inline bool operator>(const Math::Point3d &u, const Math::Point3d &v)
{
    return false;
}

inline bool operator==(const Math::Point3d &u, const Math::Point3d &v)
{
    return (u.x == v.x) &&
           (u.y == v.y) &&
           (u.z == v.z);
}

inline bool operator!=(const Math::Point3d &u, const Math::Point3d &v)
{
    return (u.x != v.x) ||
           (u.y != v.y) ||
           (u.z != v.z);
}

#endif /* !POINT3D_H */
