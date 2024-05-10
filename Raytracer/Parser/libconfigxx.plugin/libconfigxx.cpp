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

void Parser::libconfigxx::addSceneObject(const libconfig::Setting& parent)
{
    std::shared_ptr<Raytracer::ISceneObject *> so_shared_ptr;
    Raytracer::ISceneObjectFactory *soFactory = nullptr;
    std::string (*get_SOType) () = nullptr;
    Raytracer::ISceneObjectFactory *(*get_Factory) () = nullptr;
    

    std::cout << parent.getName() << std::endl;
    get_SOType = (std::string (*) ())
                 m_plugins->getPluginSym(parent.getName(), "get_SOType");
    get_Factory = (Raytracer::ISceneObjectFactory *(*) ())
                  m_plugins->getPluginSym(get_SOType() + "Factory", "get_Factory");
    soFactory = get_Factory();
    so_shared_ptr = soFactory->create(this, this->m_plugins);
    std::cout << get_SOType() << "DONE" << std::endl;    
}

void Parser::libconfigxx::parseConfig(const libconfig::Setting& parent, int _n)
{
    size_t len = 0;
    std::map<std::string, void*> plugins;
    std::string ident(_n * 4, ' ');

    len = parent.getLength();
    plugins = m_plugins->getPlugins();
    for (int i = 0; i < len; i++) {
        std::cout << ident << "$> " << parent[i].getPath() << std::endl;
        if (plugins.find(parent[i].getName()) != plugins.end()) {
            std::cout << ident << "found create " << parent[i].getPath() << std::endl;
            settingpath = parent[i].getPath();
            addSceneObject(parent[i]);
        } else {
            std::cout << ident << "not found recursion" << std::endl;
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

std::string Parser::libconfigxx::getPluginName()
{
    std::string pluginName;

    pluginName = settingpath.substr(settingpath.find_last_of('/') + 1);
    return pluginName;
}

Parser::libconfigxx::~libconfigxx()
{
}
