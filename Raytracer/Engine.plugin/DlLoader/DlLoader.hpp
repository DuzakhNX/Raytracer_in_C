/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DlLoader.hpp
*/

#ifndef DLLOADER_H
#define DLLOADER_H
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

class DlLoader {
    public:
        DlLoader();
        DlLoader(char *_dirpath, Raytracer::DlLoader_Enum _mode);
        ~DlLoader();
        std::map<std::string, void *> getPlugins();
        void loadPlugin(std::string _path);
        void loadPlugins(std::string _dirpath, Raytracer::DlLoader_Enum _mode);
        void *getPluginSym(std::string plugin_name, std::string sym_name);

    protected:
        std::map<std::string, void *> handles;
    private:
};
}

#endif /* !DLLOADER_H */
