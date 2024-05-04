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

std::map<std::string, void *> Raytracer::DlLoader::getPlugins()
{
    return handles;
}

void Raytracer::DlLoader::loadPlugin(std::string _path)
{
    char *err = NULL;
    void *handle = NULL;
    std::string plugin_name(_path);

    handle = dlopen(_path.c_str(), RTLD_LAZY);
    try {
        err = dlerror();
        if (err) {
            throw std::runtime_error(err);
        }
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    plugin_name = plugin_name.substr(plugin_name.find_last_of('/') + 1);
    plugin_name = plugin_name.substr(0, plugin_name.find(".so"));
    std::cout << " Loading plugin [" << handles.size() + 1 << "] '" << plugin_name << "'" << std::endl;
    handles.insert(std::pair<std::string, void *>(plugin_name, handle));
}

void Raytracer::DlLoader::loadPlugins(std::string _dirpath, Raytracer::DlLoader_Enum _mode)
{
    DIR * directory = NULL;
    dirent *entry = NULL;

    directory = opendir(_dirpath.c_str());
    if (!directory) {
        return;
    } else {
        entry = readdir(directory);
        while (entry) {
            if (!entry->d_name || entry->d_name[0] == '.') {
                entry = readdir(directory);
                continue;
            }
            if (entry->d_type == DT_DIR) {
                loadPlugins(_dirpath + "/" + std::string(entry->d_name), _mode);
            }
            if (entry->d_type == DT_REG) {
                loadPlugin(_dirpath + "/" + std::string(entry->d_name));
            }
            entry = readdir(directory);
        }
        closedir(directory);
    }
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
    return symbol;
}

Raytracer::DlLoader::~DlLoader()
{
    for (auto plugin : handles) {
        dlclose(plugin.second);
    }
}
