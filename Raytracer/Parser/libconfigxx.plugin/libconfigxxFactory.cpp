/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** libconfigxxFactory.cpp
*/

#include <libconfigxxFactory.hpp>

Parser::libconfigxxFactory::libconfigxxFactory()
{
}

Parser::libconfigxxFactory::~libconfigxxFactory()
{
}

Parser::IParser *Parser::libconfigxxFactory::create()
{
    return new Parser::libconfigxx;
}

extern "C" Parser::IParserFactory *get_ParserFactory()
{
    return new Parser::libconfigxxFactory;
}
