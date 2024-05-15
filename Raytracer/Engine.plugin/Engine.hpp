/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Engine.cpp
*/

#ifndef ENGINE_H
#define ENGINE_H
#include <DlLoader.hpp>
#include <IParser.hpp>
#include <IParserFactory.hpp>
#include <ISceneObject.hpp>
#include <iostream>
#include <map>
#include <memory>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <ICamera.hpp>

namespace Raytracer
{
class Engine {
    public:
        Engine();
        Engine(char *_initial_configfile);
        ~Engine();
        void run();
        Parser::IParser *loadParser(std::string _plugin_name);
        void initCamera();
        ISceneObject *findSO(std::string soType);
        void outputRenderedScene(std::string filePath);

    protected:
        Raytracer::DlLoader m_plugins;
        // IParser Dependencies
        std::shared_ptr<Parser::IParser*> m_fileParser;
        // ISceneObject Dependencies
        std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy;
        // Screen
        sf::RenderWindow window;
        sf::Event event;
        sf::Image viewport;
    private:
        char *_initial_config_file;
        bool running;
};
}

#endif /* !ENGINE_H */
