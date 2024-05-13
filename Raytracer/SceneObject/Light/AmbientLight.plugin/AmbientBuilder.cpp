/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** AmbientBuilder.hpp
*/

#include <AmbientBuilder.hpp>

extern "C" {
Light::ILightBuilder *get_Builder()
{
   return new Light::AmbientBuilder;
}
}
