/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PrimitiveDirector.cpp
*/

#ifndef PRIMITIVE_DIRECTOR
#define PRIMITIVE_DIRECTOR
#include <iostream>
#include <vector>
#include <memory>
#include <IPrimitiveBuilder.hpp>
#include <IParser.hpp>
#include <IPrimitive.hpp>

namespace Primitive
{
class PrimitiveDirector {
    public:
        PrimitiveDirector();
        ~PrimitiveDirector();
        void assignPrimitiveBuilder(std::shared_ptr<IPrimitiveBuilder *> _builder);
        void buildPrimitive(Parser::IParser *parser);
        void freePrimitiveBuilder();

    protected:
    private:
        std::shared_ptr<IPrimitiveBuilder *> m_builder;
};
}

#endif /* !PRIMITIVE_DIRECTOR */
