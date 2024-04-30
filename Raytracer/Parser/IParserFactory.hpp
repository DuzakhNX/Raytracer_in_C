/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IParserFactory.hpp
*/

#ifndef I_PARSER_FACTORY_H
#define I_PARSER_FACTORY_H
#include <IParser.hpp>
#include <memory>

namespace Parser
{
class IParserFactory {
    public:
        ~IParserFactory() {};

        virtual Parser::IParser *create() = 0;

    protected:
    private:
};
}

#endif /* !I_PARSER_FACTORY_H */
