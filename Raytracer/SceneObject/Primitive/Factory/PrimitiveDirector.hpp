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
#include <IPrimitive.hpp>

namespace Primitive
{
class PrimitiveDirector {
    public:
        PrimitiveDirector();
        ~PrimitiveDirector();
        void assignPrimitiveBuilder(std::unique_ptr<IPrimitiveBuilder> _builder) {};
        void buildPrimitve(std::vector<std::string> _data) {};
        void freePrimitive() {};

    protected:
    private:
        std::unique_ptr<IPrimitiveBuilder> m_builder;
};
}

#endif /* !PRIMITIVE_DIRECTOR */
