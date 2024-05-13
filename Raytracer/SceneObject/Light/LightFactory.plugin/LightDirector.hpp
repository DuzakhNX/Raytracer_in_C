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
#include <IParser.hpp>
#include <Point3d.hpp>

namespace Light
{
    class LightDirector
    {
    public:
        LightDirector();
        ~LightDirector();
        void assignLightBuilder(std::shared_ptr<ILightBuilder *> _builder);
        void buildLight(Parser::IParser *parser);
        void freeLightBuilder();

    protected:
    private:
        std::shared_ptr<ILightBuilder *> m_builder;
    };
}

#endif /* !LIGHT_DIRECTOR_H */
