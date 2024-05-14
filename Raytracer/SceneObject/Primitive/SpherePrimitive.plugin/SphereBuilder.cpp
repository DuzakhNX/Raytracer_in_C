/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** SphereBuilder.cpp
*/

#include "SphereBuilder.hpp"

extern "C"
{
    Primitive::IPrimitiveBuilder *get_Builder()
    {
        return new Primitive::SphereBuilder;;
    }
}
