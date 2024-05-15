/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Cone.cpp
*/

#include "Cone.hpp"
using namespace Math;

Primitive::Cone::Cone(Vector vector, double rayon, double height) : rayon(rayon), height(height)
{
    transform.position = vector.origine;
    transform.direction = vector.direction;
}

bool Primitive::Cone::hitBase(std::shared_ptr<Vector> vector, std::shared_ptr<Point3d> hitPos)
{
    Point3d cen = vector->origine;
    Point3d dire = vector->direction;
    Point3d diskNormal = {0, 0, 1};
    Point3d diskCenter = {0, 0, height};
    double dotProduct = dot(dire, diskNormal);

    if (dotProduct == 0)
    {
        return false;
    }
    double t = dot((diskCenter - cen), diskNormal) / dotProduct;
    if (t < 0)
    {
        return false;
    }
    *hitPos = cen + dire * t;
    bool check = dot(dire, diskNormal) < 0;
    if (check && hitPos->x * hitPos->x + hitPos->y * hitPos->y <= rayon * rayon)
    {
        return true;
    }
    return false;
}

bool Primitive::Cone::collideWith(std::shared_ptr<Vector> vector, std::shared_ptr<Point3d> hitPos)
{
    Point3d cen = vector->origine;
    Point3d dire = vector->direction;
    double a = dot(dire, dire) - (1 + (rayon * rayon) / (height * height)) * (dire.z * dire.z);
    Point3d dist = cen - transform.position;
    double b = 2.0 * (dot(dire, dist) - (1 + (rayon * rayon) / (height * height)) * (dire.z * dist.z));
    double c = dot(dist, dist) - (1 + (rayon * rayon) / (height * height)) * (dist.z * dist.z);
    double discriminant = b * b - 4.00 * a * c;

    if (discriminant < 0)
    {
        return false;
    }
    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    *hitPos = cen + vector->direction * t1;
    if (hitPos->z >= transform.position.z && hitPos->z <= transform.position.z + height)
    {
        if (hitBase(vector, hitPos))
        {
            return true;
        }
        return true;
    }
    return false;
}

Vector Primitive::Cone::getNormal(Point3d pos)
{
    Point3d I = transform.position + Point3d{0, 0, height};
    Point3d A = transform.position + Point3d{rayon, 0, height};
    Point3d normal = I - A;
    normal = unit_vector(normal);
    transform.normal.origine = transform.position;
    transform.normal.direction = normal;
    return transform.normal;
}

extern "C" std::string get_SOType()
{
    return "Primitive";
}
