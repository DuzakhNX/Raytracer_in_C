/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DlLoader.cpp
*/

#include "DlLoader.hpp"

Raytracer::DlLoader::DlLoader()
{
}

Raytracer::DlLoader::DlLoader(char *_dirpath, Raytracer::DlLoader_Enum _mode)
{
    loadPlugins(_dirpath, _mode);
}

void Raytracer::DlLoader::loadPlugin(char *_path)
{
    char *err = NULL;
    void *handle = NULL;
    std::string plugin_name(_path);

    handle = dlopen(_path, RTLD_LAZY);
    try {
        err = dlerror();
        if (err) {
            throw std::runtime_error(err);
        }
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    plugin_name = plugin_name.substr(plugin_name.find_last_of('/'));
    plugin_name = plugin_name.substr(0, plugin_name.find(".so"));
    std::cout << "Plugin_name: " << plugin_name << std::endl;
    handles.insert(std::pair<std::string, void *>(plugin_name, handle));
}

void Raytracer::DlLoader::loadPlugins(char *_dirpath, Raytracer::DlLoader_Enum _mode)
{
    ;
}

void *Raytracer::DlLoader::getPluginSym(std::string plugin_name, std::string sym_name)
{
    char *err = NULL;
    void *plugin = NULL;
    void *symbol = NULL;

    plugin = handles[std::string(plugin_name)];
    symbol = dlsym(plugin, (const char *)sym_name.c_str());
    err = dlerror();
    try {
        if (err) {
            throw std::runtime_error(err);
        }
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
}

Raytracer::DlLoader::~DlLoader()
{
    for (auto plugin : handles) {
        dlclose(plugin.second);
    }
}
