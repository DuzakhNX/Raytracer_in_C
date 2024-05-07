/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IDlLoader.hpp
*/

#ifndef IDLLOADER_H
#define IDLLOADER_H
#include <iostream>
#include <map>
#include <dlfcn.h>
#include <stdexcept>
#include <dirent.h>

namespace Raytracer
{

typedef enum DlLoader_Enum {
    DL_DIRONLY,
    DL_RECURSIV
}Dl_e;

class IDlLoader {
    public:
        virtual ~IDlLoader() {};
        virtual std::map<std::string, void *> getPlugins() = 0;
        virtual void loadPlugin(std::string _path) = 0;
        virtual void loadPlugins(std::string _dirpath, Raytracer::DlLoader_Enum _mode) = 0;
        virtual void *getPluginSym(std::string plugin_name, std::string sym_name) = 0;

    protected:
    private:
};
}

#endif /* !IDLLOADER_H */
