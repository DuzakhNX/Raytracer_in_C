/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des spheres
*/

#include "Cylinder.hpp"

using namespace Math;
using namespace Primitive;

Cylinder::Cylinder(Vector vector, double rayon, double height) : rayon(rayon), height(height)
{
    transform.position = vector.origine;
    transform.direction = vector.direction;
}

Point3d *Cylinder::collideWith(std::shared_ptr<Vector> vector)
{
    Point3d vectorPos = vector->origine;
    Point3d vectorAxis = vector->direction;

    Point3d dist = transform.direction - vectorPos;
    double a = vectorAxis.x * vectorAxis.x + vectorAxis.z * vectorAxis.z;
    double b = 2.0 * (dist.x * vectorAxis.x + dist.z * vectorAxis.z);
    double c = dist.x * dist.x + dist.z * dist.z - rayon * rayon;
    double discriminant = b * b - 4.0 * a * c;

    if (discriminant < 0) {
        return NULL;
    }

    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double t2 = (-b + std::sqrt(discriminant)) / (2.0 * a);

    double y1 = vectorPos.y + t1 * vectorAxis.y;
    double y2 = vectorPos.y + t2 * vectorAxis.y;

    double minY = std::min(y1, y2);
    double maxY = std::max(y1, y2);

    if (minY > height || maxY < 0) {
        return NULL;
    }

    double t = (minY < 0) ? t2 : t1;

    Point3d hitPos = vectorPos + vectorAxis * t;
    vector->direction = hitPos;
    transform.normal.origine = transform.position;
    transform.normal.direction = hitPos;
    return &hitPos;
}

Vector Cylinder::getNormal()
{
    return transform.normal;
}
