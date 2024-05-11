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
        Point3d pos;
        Vector3d direction;
        float brightness;
        Color ambientColor;
        Color color;
        Directional(Color, float, Point3d, Vector3d);
        ~Directional() = default;
        Color getLightColor() final;
        Color getAmbientColor() final;
        Vector3d getLightDirection(std::shared_ptr<Vector>) final;

    protected:
    private:
    };
}

#endif /* !DIRECTIONAL_LIGHT_H */
