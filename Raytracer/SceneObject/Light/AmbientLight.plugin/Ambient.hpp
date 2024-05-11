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
        Point3d pos;
        Vector3d direction;
        float brightness;
        Color ambientColor;
        Color color;
        Ambient(Color, float, Point3d);
        ~Ambient() {}
        Color getLightColor() final;
        Color getAmbientColor() final;
        Vector3d getLightDirection(std::shared_ptr<Vector>) final;

    protected:
    private:
    };
}

#endif /* !AMBIENT_LIGHT_H */
