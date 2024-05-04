/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IParser.hpp
*/

#ifndef I_PARSER_H
#define I_PARSER_H
#include <iostream>
#include <map>
#include <ISceneObject.hpp>

namespace Parser
{
class IParser {
    public:
        virtual ~IParser() {};
        virtual std::map<std::string, Raytracer::ISceneObject*> parseFile(std::string _path) = 0;

    protected:
    private:
};
}

#endif /* !I_PARSER_H */
