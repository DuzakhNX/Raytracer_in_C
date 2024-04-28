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
#include <vector>
#include <memory>

namespace Primitive
{
class PrimitiveFactory : public Raytracer::ISceneObjectFactory {
    public:
        PrimitiveFactory();
        ~PrimitiveFactory();
        std::unique_ptr<Raytracer::ISceneObject> create(std::vector<std::string> _data) {};

    protected:
    private:
};
}

#endif /* !PRIMITIVE_FACTORY_H */
