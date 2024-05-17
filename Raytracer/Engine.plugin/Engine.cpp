/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Engine.cpp
*/

#include <Engine.hpp>
#include <string.h>
#include <ostream>
#include <iostream>
#include <fstream>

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

    getParserFactory = (Parser::IParserFactory * (*)())
                           m_plugins.getPluginSym(_plugin_name, "get_ParserFactory");
    _ParserFactory = getParserFactory();
    return _ParserFactory->create();
}

Raytracer::Engine::Engine(char *_configfile_path)
{
    running = true;
    _initial_config_file = strdup(_configfile_path);
    m_plugins.loadPlugins("./plugins", Raytracer::Dl_e::DL_RECURSIV);
    m_fileParser = std::make_shared<Parser::IParser *>(loadParser("libconfigxx"));
    viewport.create(500, 281);
}

void Raytracer::Engine::run()
{
    if (_initial_config_file)
    {
        m_hierarchy = (*m_fileParser.get())
                          ->parseFile(_initial_config_file, &m_plugins);
    }
    initCamera();
    ISceneObject *camera = findSO("Camera");
    if (camera)
    {
        camera->renderScene(m_hierarchy);
        outputRenderedScene("./screenshots/test.ppm");
    }
    /*
    window.create(sf::VideoMode(viewport.getSize().x, viewport.getSize().y),
                  "Raytracer",
                  sf::Style::Close,
                  sf::ContextSettings(sf::ContextSettings::Default));
    auto desktop = sf::VideoMode::getDesktopMode();
    window.setPosition({(int)desktop.width / 2 - (int)(viewport.getSize().x) / 2,
                        (int)desktop.height / 2 - (int)(viewport.getSize().y) / 2});
    window.setFramerateLimit(30);
    while (running)
    {
        if (window.isOpen())
        {
            while (window.pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                {
                    window.close();
                    running = false;
                }
            }
            sf::Texture texture;
            texture.loadFromImage(viewport, sf::IntRect());
            sf::Sprite sprite;
            sprite.setTexture(texture, false);
            window.draw(sprite, sf::RenderStates::Default);
            window.display();
        }
    }
    */
}

Raytracer::ISceneObject *Raytracer::Engine::findSO(std::string soType)
{
    Raytracer::ISceneObject *so = nullptr;

    for (auto elem : m_hierarchy)
    {
        so = (*elem.second.get());
        if (so->soType == "Camera")
        {
            return so;
        }
    }
    return nullptr;
}

void Raytracer::Engine::initCamera()
{
    Raytracer::ISceneObject *so = nullptr;

    for (auto elem : m_hierarchy)
    {
        std::cout << elem.first << std::endl;
        so = (*elem.second.get());
        if (so->soType == "Camera")
        {
            std::cout << "setupCamera()" << std::endl;
            so->setupRays(viewport, viewport.getSize());
        }
    }
}

Raytracer::Engine::~Engine()
{
}

void Raytracer::Engine::outputRenderedScene(std::string filename)
{
    std::ofstream file;
    std::string buf;

    file.open(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("FailEd to open viewport image");
    }
    buf += "P3\n";
    buf += std::to_string(viewport.getSize().x);
    buf += " ";
    buf += std::to_string(viewport.getSize().y);
    buf += "\n255\n";
    for (int y = 0; y < viewport.getSize().y; y++)
    {
        for (int x = 0; x < viewport.getSize().x; x++)
        {
            sf::Color pixel = viewport.getPixel(x, y);
            buf += std::to_string(pixel.r) + ' ' + std::to_string(pixel.g) + ' ' + std::to_string(pixel.b) + '\n';
        }
    }
    file.write(buf.c_str(), buf.size());
    file.close();
}
