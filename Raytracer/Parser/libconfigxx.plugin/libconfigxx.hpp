/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** libconfixx.hpp
*/

#ifndef LIB_CONFIGXX_H
#define LIB_CONFIGXX_H
#include <iostream>
#include <map>
#include <DlLoader.hpp>
#include <IParser.hpp>
#include <ISceneObjectFactory.hpp>
#include <ISceneObject.hpp>
#include <libconfig.h++>
#include <Point3d.hpp>
#include <IMaterial.hpp>
#include <IMaterialFactory.hpp>

namespace Parser
{
class libconfigxx : public Parser::IParser {
    public:
        libconfigxx();
        ~libconfigxx();
        std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> parseFile(
            std::string _path, Raytracer::IDlLoader *plugins) override;
        void parseConfig(const libconfig::Setting& parent, int _n);
        void addSceneObject(const libconfig::Setting& parent);
        std::string getPluginName() override;
        sf::Vector2u getDim2d(std::string _varname) override;
        Math::Point3d getPosition(std::string _varname) override;
        Math::Point3d getRotation(std::string _varname) override;
        double getDouble(std::string _varname) override;
        std::map<std::string, std::any> getParameter() override;
        Material::IMaterial *getMaterial(std::string _varname) override;

        std::string settingpath;
    private:
        libconfig::Config cfg;
        std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects;
        Raytracer::IDlLoader *m_plugins;
};
}

#endif /* !LIB_CONFIGXX_H */
