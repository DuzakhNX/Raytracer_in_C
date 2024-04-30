/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** libconfigxx.hpp
*/

#ifndef LIB_CONFIGXX_FACTORY_H
#define LIB_CONFIGXX_FACTORY_H
#include <IParserFactory.hpp>
#include <libconfigxx.hpp>

namespace Parser {
class libconfigxxFactory : public Parser::IParserFactory {
    private:
    public:
        libconfigxxFactory();
        ~libconfigxxFactory();
        Parser::IParser *create() override;
};
}

#endif /* !LIB_CONFIGXX_FACTORY_H */
