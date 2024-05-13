/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ambient.hpp
*/

#ifndef AMBIENT_LIGHT_H
#define AMBIENT_LIGHT_H
#include <ILight.hpp>
#include <Color.hpp>

namespace Light
{
    class Ambient : public ILight
    {
    public:
        Ambient();
        ~Ambient() {};
        Material::Color getEffect(double dist) override;
        bool collideWith(std::shared_ptr<Math::Point3d>, std::shared_ptr<Math::Point3d>) override;

    protected:
    private:
    };
}

#endif /* !AMBIENT_LIGHT_H */
