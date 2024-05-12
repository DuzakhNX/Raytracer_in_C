/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** LightFactory.cpp
*/

#include "LightFactory.hpp"

Light::LightFactory::LightFactory()
{
}

Light::LightFactory::~LightFactory()
{
}

std::shared_ptr<Raytracer::ISceneObject *>
Light::LightFactory::create(Parser::IParser *parser, Raytracer::IDlLoader *plugins)
{
    Raytracer::ISceneObject *so_ptr = nullptr;
    std::shared_ptr<Raytracer::ISceneObject *> so_shared_ptr;
    Light::LightDirector cameraDirector;
    std::shared_ptr<Light::ILightBuilder *> builder;
    Light::ILightBuilder *(*get_Builder)() = nullptr;

    get_Builder = (Light::ILightBuilder * (*)())
                      plugins->getPluginSym(parser->getPluginName(), "get_Builder");
    builder = std::make_shared<Light::ILightBuilder *>(get_Builder());
    cameraDirector.assignLightBuilder(builder);
    cameraDirector.buildLight(parser);
    so_ptr = (*builder.get())->getLight();
    so_shared_ptr = std::make_shared<Raytracer::ISceneObject *>(so_ptr);
    (*so_shared_ptr.get())->soType = "Light";
    return so_shared_ptr;
}

extern "C"
{
    Raytracer::ISceneObjectFactory *get_Factory()
    {
        return new Light::LightFactory;
    }
}
