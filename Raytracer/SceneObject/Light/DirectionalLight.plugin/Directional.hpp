/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Directional.hpp
*/

#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H
#include <ILight.hpp>

namespace Light
{
    class Directional : public ILight
    {
    public:
        Directional();
        ~Directional() {};

    protected:
    private:
    };
}

#endif /* !DIRECTIONAL_LIGHT_H */
