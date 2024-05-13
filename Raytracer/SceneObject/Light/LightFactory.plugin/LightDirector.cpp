/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** LightDirector.cpp
*/

#include <LightDirector.hpp>

Light::LightDirector::LightDirector()
{
}

void Light::LightDirector::assignLightBuilder(std::shared_ptr<ILightBuilder *> _builder)
{
    m_builder = _builder;
}

void Light::LightDirector::buildLight(Parser::IParser *parser)
{
    std::cout << "Building Light: START" << std::endl;
    (*m_builder.get())->setPosition(parser->getPosition("position"));
    (*m_builder.get())->setLuminosity(parser->getDouble("luminosity"));
    (*m_builder.get())->setMaterial(parser->getMaterial("material"));
    std::cout << "Building Light: DONE" << std::endl;
}

void Light::LightDirector::freeLightBuilder()
{
    ;
}

Light::LightDirector::~LightDirector()
{
}
