/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PrimitiveDIrector.cpp
*/

#include "PrimitiveDirector.hpp"

Primitive::PrimitiveDirector::PrimitiveDirector()
{
}

void Primitive::PrimitiveDirector::assignPrimitiveBuilder(std::shared_ptr<IPrimitiveBuilder *> _builder)
{
    m_builder = _builder;
}

void Primitive::PrimitiveDirector::buildPrimitive(Parser::IParser *parser)
{
    std::cout << "Building Primitive: START" << std::endl;
    (*m_builder.get())->setGeometry(parser->getParameter());
    (*m_builder.get())->setPosition(parser->getPosition("position"));
    (*m_builder.get())->setLuminosity(parser->getDouble("luminosity"));
    (*m_builder.get())->setMaterial(parser->getMaterial("material"));
    (*m_builder.get())->setSmoothness(parser->getDouble("smoothness"));
    std::cout << "Building Primitive: DONE" << std::endl;
}

void Primitive::PrimitiveDirector::freePrimitiveBuilder()
{
    ;
}

Primitive::PrimitiveDirector::~PrimitiveDirector()
{
}
