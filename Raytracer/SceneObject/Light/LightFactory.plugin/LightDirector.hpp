/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** LightDirector.hpp
*/

#ifndef LIGHT_DIRECTOR_H
#define LIGHT_DIRECTOR_H
#include <iostream>
#include <vector>
#include <memory>
#include <ILightBuilder.hpp>
#include <ILight.hpp>

namespace Light
{
class LightDirector {
    public:
        LightDirector();
        ~LightDirector();
        void assignLightBuilder(std::unique_ptr<ILightBuilder> _builder) {};
        void buildLight(std::vector<std::string> _data) {};
        void freeLightBuilder() {};

    protected:
    private:
        std::unique_ptr<ILightBuilder> m_builder;
};
}

#endif /* !LIGHT_DIRECTOR_H */
