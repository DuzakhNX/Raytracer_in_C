/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** CLasse de gestion des builders de plann
*/

#pragma once

#include <IPrimitiveBuilder.hpp>
#include <Plan.hpp>

namespace Primitive
{
    class PlanBuilder : public Primitive::IPrimitiveBuilder
    {
    public:
        PlanBuilder(){};
        void setPosition(Math::Point3d pos) final
        {
            plan.transform.position = pos;
            plan.transform.direction = pos + Point3d{10, 0, 0};
        }
        void setGeometry(std::map<std::string, std::any> geo) final
        {
            double x = 0, y = 0, z = 0, ray = 0;
            if (geo.find("x") != geo.end())
            {
                x = std::any_cast<double>(geo["x"]);
            }
            if (geo.find("y") != geo.end())
            {
                y = std::any_cast<double>(geo["y"]);
            }
            if (geo.find("z") != geo.end())
            {
                z = std::any_cast<double>(geo["z"]);
            }
            if (geo.find("luminosity") != geo.end())
            {
                setLuminosity(std::any_cast<double>(geo["luminosity"]));
            }
            if (geo.find("smoothness") != geo.end())
            {
                setSmoothness(std::any_cast<double>(geo["smoothness"]));
            }
        }
        void setMaterial(Material::IMaterial *mat) final
        {
            plan.material = mat;
            plan.emittedColor = mat;
        }
        void setLuminosity(double luminosity) final
        {
            plan.luminosity = luminosity;
        }
        void setSmoothness(double smoothness) final
        {
            plan.smoothness = smoothness;
        }
        Primitive::IPrimitive *getPrimitive() final
        {
            Primitive::Plan *ptr = nullptr;

            ptr = new Plan(plan);
            return ptr;
        }

    protected:
    private:
        Primitive::Plan plan;
    };
}
