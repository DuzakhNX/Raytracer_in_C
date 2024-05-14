/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PrimitiveFactory.cpp
*/

#include "PrimitiveFactory.hpp"

Primitive::PrimitiveFactory::PrimitiveFactory()
{
}

Primitive::PrimitiveFactory::~PrimitiveFactory()
{
}

std::shared_ptr<Raytracer::ISceneObject *>
Primitive::PrimitiveFactory::create(Parser::IParser *parser, Raytracer::IDlLoader *plugins)
{
    Raytracer::ISceneObject *so_ptr = nullptr;
    std::shared_ptr<Raytracer::ISceneObject *> so_shared_ptr;
    Primitive::PrimitiveDirector primitiveDirector;
    std::shared_ptr<Primitive::IPrimitiveBuilder *> builder;
    Primitive::IPrimitiveBuilder *(*get_Builder)() = nullptr;

    std::cout << parser->getPluginName() << std::endl;
    get_Builder = (Primitive::IPrimitiveBuilder * (*)())
                      plugins->getPluginSym(parser->getPluginName(), "get_Builder");
    builder = std::make_shared<Primitive::IPrimitiveBuilder *>(get_Builder());
    primitiveDirector.assignPrimitiveBuilder(builder);
    primitiveDirector.buildPrimitive(parser);
    so_ptr = (*builder.get())->getPrimitive();
    so_shared_ptr = std::make_shared<Raytracer::ISceneObject *>(so_ptr);
    (*so_shared_ptr.get())->soType = "Primitive";
    return so_shared_ptr;
}

extern "C"
{
    Raytracer::ISceneObjectFactory *get_Factory()
    {
        return new Primitive::PrimitiveFactory;
    }
}
