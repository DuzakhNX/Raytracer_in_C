/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** LightFactory.hpp
*/

#ifndef LIGHT_FACTORY_H
#define LIGHT_FACTORY_H
#include <iostream>
#include <vector>
#include <memory>
#include <ISceneObjectFactory.hpp>
#include <ISceneObject.hpp>
#include <LightDirector.hpp>

namespace Light {
class LightFactory : public Raytracer::ISceneObjectFactory {
    public:
        LightFactory();
        ~LightFactory();
        std::shared_ptr<Raytracer::ISceneObject *> create(Parser::IParser *, Raytracer::IDlLoader *) override;

    protected:
    private:
};
}

#endif /* !LIGHT_FACTORY_H */
