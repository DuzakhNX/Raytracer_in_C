/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plan.cpp
*/

#include "Plan.hpp"
using namespace Math;

Point3d rotatePoint(const Point3d &point, double angleX, double angleY, double angleZ)
{
    Point3d res = {0, 0, 0};
    double rotX = point.x;
    double rotY = cos(angleX) * point.y - sin(angleX) * point.z;
    double rotZ = sin(angleX) * point.y + cos(angleX) * point.z;
    double computeX = cos(angleY) * rotX + sin(angleY) * rotZ;
    double computeY = rotY;
    double computeZ = -sin(angleY) * rotX + cos(angleY) * rotZ;

    res = {
        cos(angleZ) * computeX - sin(angleZ) * computeY,
        sin(angleZ) * computeX + cos(angleZ) * computeY,
        computeZ};

    return res;
}

Primitive::Plan::Plan(Vector vector)
{
    transform.position = vector.origine;
    transform.direction = vector.direction;
    double X = transform.direction.x * pi / 180.0;
    double Y = transform.direction.y * pi / 180.0;
    double Z = transform.direction.z * pi / 180.0;
    Point3d B = transform.position;
    Point3d R = {transform.position.x + 40, transform.position.y, transform.position.z};
    Point3d S = {transform.position.x, transform.position.y + 40, transform.position.z};
    Point3d rotB = rotatePoint(B, X, Y, Z);
    Point3d rotR = rotatePoint(R, X, Y, Z);
    Point3d rotS = rotatePoint(S, X, Y, Z);
    Point3d BR = rotR - rotB;
    Point3d BS = rotS - rotB;

    transform.normal.origine = vector.origine;
    transform.normal.direction = cross(BR, BS);
    transform.normal.direction = unit_vector(transform.normal.direction);
}

bool Primitive::Plan::collideWith(std::shared_ptr<Vector> vector, std::shared_ptr<Point3d> hitPos)
{
    Point3d cen = vector->origine;
    Vector3d dire = vector->direction;
    double produit = dot(dire, transform.normal.direction);

    if (produit == 0)
    {
        return false;
    }
    double t = (dot(transform.normal.direction, transform.position - cen)) / produit;
    if (t < 0)
    {
        return false;
    }
    *hitPos = cen + dire * t;
    Point3d localHitPos = *hitPos - transform.position;
    Point3d pointHitRot = rotatePoint(localHitPos, -transform.direction.x, -transform.direction.y, -transform.direction.z);
    if (pointHitRot.x <= 40 && pointHitRot.x >= -40 && pointHitRot.y <= 40 && pointHitRot.y >= -40)
    {
        return true;
    }
    return false;
}

Vector Primitive::Plan::getNormal(Point3d pos)
{
    return transform.normal;
}

extern "C" std::string get_SOType()
{
    return "Primitive";
}