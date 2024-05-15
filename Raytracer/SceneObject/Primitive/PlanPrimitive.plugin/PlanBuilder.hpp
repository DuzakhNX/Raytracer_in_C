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
        }
        void setGeometry(std::map<std::string, std::any> geo) final
        {
            double x = 0, y = 0, z = 0, ray = 0;
        }
        Primitive::IPrimitive *getPrimitive() final
        {
            Primitive::Plan *ptr = nullptr;

            ptr = new Plan(plan);
            return ptr;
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

extern "C"
{
    Primitive::IPrimitiveBuilder *get_Builder()
    {
        return new Primitive::PlanBuilder;
    }
}
