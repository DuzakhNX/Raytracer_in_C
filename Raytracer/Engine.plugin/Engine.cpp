/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Engine.cpp
*/

#include <Engine.hpp>
#include <string.h>

Raytracer::Engine::Engine()
{
    ;
}

#include <unistd.h>

Parser::IParser *Raytracer::Engine::loadParser(std::string _plugin_name)
{
    Parser::IParserFactory *(*getParserFactory)() = NULL;
    Parser::IParserFactory *_ParserFactory = NULL;
    void *parser_ptr = NULL;

    getParserFactory = (Parser::IParserFactory *(*)())
                        m_plugins.getPluginSym(_plugin_name, "get_ParserFactory");
    printf("YOW\n");
    _ParserFactory = getParserFactory();
    printf("WOY\n");
    return _ParserFactory->create();
}

Raytracer::Engine::Engine(char *_configfile_path)
{
    running = true;
    _initial_config_file = strdup(_configfile_path);
    m_plugins.loadPlugins("./plugins", Raytracer::Dl_e::DL_RECURSIV);
    printf("AZERTY\n");
    m_fileParser = std::make_shared<Parser::IParser*>(loadParser("libconfigxx"));
    printf("QWERTY\n");
}

void Raytracer::Engine::run()
{
    if (_initial_config_file) {
        (*m_fileParser.get())->parseFile(_initial_config_file, &m_plugins);
    }
    while (running) {
        std::cout << "Running Engine" << std::endl;
        running = false;
    }
}

Raytracer::Engine::~Engine()
{
}
