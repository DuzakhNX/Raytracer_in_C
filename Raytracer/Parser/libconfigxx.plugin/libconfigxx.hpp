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

namespace Parser
{
class libconfigxx : public Parser::IParser {
    public:
        libconfigxx();
        ~libconfigxx();
        std::map<std::string, Raytracer::ISceneObject*> parseFile(
            std::string _path, Raytracer::IDlLoader *plugins) override;
        void parseConfig(const libconfig::Setting& parent, int _n);
        void addSceneObject(const libconfig::Setting& parent);
        std::string getPluginName() override;

        std::string settingpath;
    private:
        libconfig::Config cfg;
        std::map<std::string, Raytracer::ISceneObject*> sceneObjects;
        Raytracer::IDlLoader *m_plugins;
};
}

#endif /* !LIB_CONFIGXX_H */
