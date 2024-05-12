/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion de la sphere
*/

#include "Sphere.hpp"
using namespace Primitive;

Sphere::Sphere(Vector vector, double rayon) : rayon(rayon)
{
    transform.position = vector.origine;
    transform.direction = vector.direction;
}

Point3d *Sphere::collideWith(std::shared_ptr<Vector> vector, std::shared_ptr<Point3d> hitPos)
{
    Point3d vectorPos = vector->origine;
    Point3d vectorAxis = vector->direction;
    double a = dot(vectorAxis, vectorAxis);
    Point3d dist = vectorPos - transform.position;
    double b = 2.0 * dot(dist, vectorAxis);
    double c = dot(dist, dist) - rayon * rayon;
    double discriminant = b * b - 4.00 * a * c;

    if (discriminant < 0) {
        return NULL;
    }
    double t = (-b - std::sqrt(discriminant)) / (2.0 * a);
    if (t < 0) {
        return NULL;
    }
    *hitPos = vectorPos + vectorAxis * t;
    vector->origine = *hitPos;
    transform.normal.origine = transform.position;
    transform.normal.direction = *hitPos;
    return hitPos.get();
}

Vector Sphere::getNormal()
{
    return transform.normal;
}
