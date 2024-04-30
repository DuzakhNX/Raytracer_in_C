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

namespace Raytracer
{
class Engine {
    public:
        Engine();
        Engine(char *_initial_configfile);
        ~Engine();
        void run();
        Parser::IParser *loadParser(std::string _plugin_name);

    protected:
        Raytracer::DlLoader m_plugins;
        // IParser Dependencies;
        std::shared_ptr<Parser::IParserFactory> parserFactory;
        std::shared_ptr<Parser::IParser> m_fileParser;
        //
        std::map<std::string, Raytracer::ISceneObject*> m_hierarchy;
    private:
        char *_initial_config_file;
        bool running;
};
}

#endif /* !ENGINE_H */
