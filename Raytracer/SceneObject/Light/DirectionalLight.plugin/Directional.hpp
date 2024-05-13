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
    class Directional : public ILight {
    public:
        Directional();
        ~Directional() {};
        Material::Color getEffect(double dist) override;
        bool collideWith(std::shared_ptr<Math::Vector>, std::shared_ptr<Math::Point3d>) override;

    protected:
    private:
    };
}

#endif /* !DIRECTIONAL_LIGHT_H */
