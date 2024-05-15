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
#include <IMaterial.hpp>
#include <IPrimitive.hpp>

namespace Primitive
{
class IPrimitiveBuilder {
    public:
        virtual ~IPrimitiveBuilder() {};
        virtual void setPosition(Math::Point3d pos) = 0;
        virtual void setLuminosity(double luminosity) = 0;
        virtual void setGeometry(std::map<std::string, std::any>) = 0;
        virtual void setMaterial(Material::IMaterial *) = 0;
        virtual void setSmoothness(double smoothness) = 0;
        virtual Primitive::IPrimitive *getPrimitive() = 0;

    protected:
    private:
};
}

#endif /* !I_PRIMITIVE_BUILDER_H */
