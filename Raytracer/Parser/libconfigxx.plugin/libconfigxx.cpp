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

void Parser::libconfigxx::addSceneObject(const std::string plugin_name)
{
    std::shared_ptr<Raytracer::ISceneObject *> so_shared_ptr;
    Raytracer::ISceneObjectFactory *soFactory = nullptr;
    std::string (*get_SOType) () = nullptr;
    Raytracer::ISceneObjectFactory *(*get_Factory) () = nullptr;
    

    std::cout << "found plugin: " << plugin_name << std::endl;
    get_SOType = (std::string (*) ())
                 m_plugins->getPluginSym(plugin_name, "get_SOType");
    get_Factory = (Raytracer::ISceneObjectFactory *(*) ())
                  m_plugins->getPluginSym(get_SOType() + "Factory", "get_Factory");
    soFactory = get_Factory();
    so_shared_ptr = soFactory->create(this, this->m_plugins);
    size_t so_name_cnt = 0;
    for (auto so : sceneObjects) {
        if (so.first.find(plugin_name) != std::string::npos) {
            so_name_cnt++;
        }
    }
    std::string so_name_count = '(' + std::to_string(so_name_cnt) + ')';
    auto new_so = std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject *>>
    (plugin_name + so_name_count, so_shared_ptr);
    sceneObjects.emplace(new_so);
    puts("");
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
        if (parent.isList() && plugins.find(parent[i]["type"]) != plugins.end()) {
            std::cout << ident << "In path: " << parent[i].getPath() << std::endl;
            settingpath = parent[i].getPath() + '.' + parent[i]["type"].c_str();
            addSceneObject(parent[i]["type"]);
        } else {
            std::cout << ident << "not found recursion" << std::endl;
            parseConfig(parent[i], _n + 1);
        }
    }
}

std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>>
    Parser::libconfigxx::parseFile(
        std::string _path, Raytracer::IDlLoader *plugins)
{
    cfg.readFile(_path.c_str());
    printf("Parsing\n\n");
    libconfig::Setting& root = cfg.getRoot();
    this->m_plugins = plugins;
    printf("Parsing\n\n");
    parseConfig(root, 0);
    return sceneObjects;
}

std::string Parser::libconfigxx::getPluginName()
{
    std::string pluginName;

    pluginName = settingpath.substr(settingpath.find_last_of('.') + 1);
    return pluginName;
}

sf::Vector2u Parser::libconfigxx::getDim2d(std::string _varname)
{
    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1) + '.' + _varname);
    std::cout << sett.getName() << std::endl;
    return sf::Vector2u(sett[0], sett[1]);
}

Math::Point3d Parser::libconfigxx::getPosition(std::string _varname)
{
    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1) + '.' + _varname);
    std::cout << sett.getName() << std::endl;
    return Math::Point3d(sett[0], sett[1], sett[2]);
}
Math::Point3d Parser::libconfigxx::getRotation(std::string _varname)
{
    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1) + '.' + _varname);
    std::cout << sett.getName() << std::endl;
    return Math::Point3d(sett[0], sett[1], sett[2]);
}
double Parser::libconfigxx::getDouble(std::string _varname)
{
    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1) + '.' + _varname);
    std::cout << sett.getName() << std::endl;
    return sett;
}
std::map<std::string, std::any> Parser::libconfigxx::getParameter()
{
    std::map<std::string, std::any> params;

    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1));
    std::cout << sett.getPath() << std::endl;
    for (int i = 0; i < sett.getLength(); i++) {
        std::pair<std::string, std::any> pair;
        pair.first = sett[i].getName();
        if (sett[i].isNumber()) {
            double nbr;
            nbr = sett[i];
            pair.second = nbr;
            params.insert(pair);
        } else if (sett[i].isScalar()) {
            pair.second = sett[i].c_str();
            params.insert(pair);
        }
    }
    return params;
}

Material::IMaterial *Parser::libconfigxx::getMaterial(std::string _varname)
{
    Material::IMaterialFactory *(*get_materialFactory) () = nullptr;
    Material::IMaterialFactory *materialFactory = nullptr;
    Material::IMaterial *material = nullptr;
    libconfig::Setting& sett = cfg.lookup(settingpath.substr(0, settingpath.find_last_of('.') - 1) + '.' + _varname);
    std::string materialType = sett["type"];

    std::cout << materialType << std::endl;
    get_materialFactory = (Material::IMaterialFactory *(*) ())
                      m_plugins->getPluginSym(materialType, "get_MaterialFactory");
    materialFactory = get_materialFactory();
    std::vector<std::any> source_val;
    double nbr = 0;
    std::string str;
    for (int i = 0; i < sett["source"].getLength(); i++) {
        if (sett["source"][i].isNumber()) {
            nbr = sett["source"][i];
            source_val.push_back(nbr);
        } else if (sett["source"][i].isScalar()) {
            str = sett["source"][i].c_str();
            source_val.push_back(str);
        }
    }
    material = materialFactory->create(source_val);
    return material;
}

Parser::libconfigxx::~libconfigxx()
{
}
