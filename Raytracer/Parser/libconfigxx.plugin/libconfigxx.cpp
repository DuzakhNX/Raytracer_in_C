/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** libconfigxx.cpp
*/

#include <libconfigxx.hpp>

Parser::libconfigxx::libconfigxx()
{
    std::cout << "Parser libconfigxx is running" << std::endl;
}

void Parser::libconfigxx::parseConfig(const libconfig::Setting& parent, int _n)
{
    size_t len = 0;
    std::map<std::string, void*> plugins;
    std::string ident(_n * 4, ' ');

    len = parent.getLength();
    plugins = m_plugins->getPlugins();
    for (int i = 0; i < len; i++) {
        std::cout << ident << parent[i].getName() << std::endl;
        std::cout << ident << "$> " << parent[i].getPath() << std::endl;
        if (plugins.find(parent[i].getName()) != plugins.end()) {
            std::cout << "  found create" << parent[i].getPath() << std::endl;
        } else {
            std::cout << "  not found recursion" << std::endl;
            parseConfig(parent[i], _n + 1);
        }
    }
}

std::map<std::string, Raytracer::ISceneObject*>
    Parser::libconfigxx::parseFile(
        std::string _path, Raytracer::IDlLoader *plugins)
{
    cfg.readFile(_path.c_str());
    libconfig::Setting& root = cfg.getRoot();
    this->m_plugins = plugins;
    printf("Parsing\n");
    parseConfig(root, 0);
    return sceneObjects;
}

Parser::libconfigxx::~libconfigxx()
{
}
