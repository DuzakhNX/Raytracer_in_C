/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IParser.hpp
*/

#ifndef I_PARSER_H
#define I_PARSER_H
#include <iostream>
#include <map>
#include <DlLoader.hpp>
#include <ISceneObject.hpp>
#include <SFML/System.hpp>
#include <Point3d.hpp>
#include <any>
#include <IMaterial.hpp>

namespace Parser
{
class IParser {
    public:
        virtual ~IParser() {};
        virtual std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> parseFile(
            std::string _path, Raytracer::IDlLoader *plugins) = 0;
        virtual std::string getPluginName() = 0;
        // Setting up the SceneObject
        virtual sf::Vector2u getDim2d(std::string _varname) = 0;
        virtual Math::Point3d getPosition(std::string _varname) = 0;
        virtual Math::Point3d getRotation(std::string _varname) = 0;
        virtual double getDouble(std::string _varname) = 0;
        virtual std::map<std::string, std::any> getParameter() = 0;
        virtual Material::IMaterial *getMaterial(std::string _varname) = 0;

    protected:
    private:
};
}

#endif /* !I_PARSER_H */
