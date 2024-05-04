/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** libconfixx.hpp
*/

#ifndef LIB_CONFIGXX_H
#define LIB_CONFIGXX_H
#include <IParser.hpp>
#include <iostream>
#include <map>
#include <ISceneObjectFactory.hpp>
#include <ISceneObject.hpp>

namespace Parser
{
class libconfigxx : public Parser::IParser {
    private:
    public:
        libconfigxx();
        ~libconfigxx();
        std::map<std::string, Raytracer::ISceneObject*> parseFile(std::string _path) override;

};
}

#endif /* !LIB_CONFIGXX_H */
