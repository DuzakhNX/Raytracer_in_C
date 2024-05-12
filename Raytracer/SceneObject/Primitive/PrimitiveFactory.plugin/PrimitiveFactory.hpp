/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PrimitiveFactory.hpp
*/

#ifndef PRIMITIVE_FACTORY_H
#define PRIMITIVE_FACTORY_H
#include <ISceneObjectFactory.hpp>
#include <iostream>
#include <PrimitiveDirector.hpp>
#include <vector>
#include <memory>

namespace Primitive
{
class PrimitiveFactory : public Raytracer::ISceneObjectFactory {
    public:
        PrimitiveFactory();
        ~PrimitiveFactory();
        std::shared_ptr<Raytracer::ISceneObject *> create(Parser::IParser *parser, Raytracer::IDlLoader *plugins) override;

    protected:
    private:
};
}

#endif /* !PRIMITIVE_FACTORY_H */
