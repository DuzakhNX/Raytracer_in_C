/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ambient.hpp
*/

#ifndef AMBIENT_LIGHT_H
#define AMBIENT_LIGHT_H
#include <ILight.hpp>

namespace Light
{
    class Ambient : public ILight
    {
    public:
        Ambient();
        ~Ambient() {};

    protected:
    private:
    };
}

#endif /* !AMBIENT_LIGHT_H */
