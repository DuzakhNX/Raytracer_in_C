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
#include <any>
#include <map>

namespace Primitive
{
class IPrimitiveBuilder {
    public:
        virtual ~IPrimitiveBuilder() {};
        virtual void setPosition(Math::Point3d pos);
        virtual void setGeometry(std::map<std::string, std::any>);
        virtual void setMaterial();
        virtual Primitive::IPrimitive *getPrimitive() = 0;

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_BUILDER_H */
