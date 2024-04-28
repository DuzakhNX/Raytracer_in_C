/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IPrimitiveBuilder.hpp
*/

#ifndef I_PRIMITIVE_BUILDER_H
#define I_PRIMITIVE_BUILDER_H
#include <iostream>
#include <vector>

namespace Primitive
{
class IPrimitiveBuilder {
    public:
        virtual ~IPrimitiveBuilder() {};
        virtual void setPosition(std::vector<std::string> _data) {};
        virtual void setGeometry(std::vector<std::string> _data) {};
        virtual void setMaterial(std::vector<std::string> _data) {};

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_BUILDER_H */
