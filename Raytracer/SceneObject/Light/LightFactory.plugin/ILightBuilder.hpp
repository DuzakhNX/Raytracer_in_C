/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ILightBuilder.hpp
*/

#ifndef I_LIGHT_BUILDER_H
#define I_LIGHT_BUILDER_H
#include <iostream>
#include <vector>

namespace Light
{
class ILightBuilder {
    public:
        virtual ~ILightBuilder() {};
        virtual void setDiffuseMultiplier(std::vector<std::string> _data) {};
        virtual void setAmbientMultiplier(std::vector<std::string> _data) {};
        virtual void setPosition(std::vector<std::string> _data) {};

    protected:
    private:
};
}

#endif /* !I_LIGHT_BUILDER_H */
