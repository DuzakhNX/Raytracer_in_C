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

std::map<std::string, Raytracer::ISceneObject*>
    Parser::libconfigxx::parseFile(std::string _path)
{
    printf("Parsing\n");
    return std::map<std::string, Raytracer::ISceneObject*>();
}

Parser::libconfigxx::~libconfigxx()
{
}
