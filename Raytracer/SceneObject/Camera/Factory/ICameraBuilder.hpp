/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ICameraBuilder.hpp
*/

#ifndef I_CAMERA_BUILDER_H
#define I_CAMERA_BUILDER_H
#include <iostream>
#include <vector>

namespace Camera
{
class ICameraBuilder {
    public:
        virtual ~ICameraBuilder() {};
        virtual void setResolution(std::vector<std::string> _data) {};
        virtual void setFov(std::vector<std::string> _data) {};
        virtual void setPosition(std::vector<std::string> _data) {};
        virtual void setRotation(std::vector<std::string> _data) {};

    protected:
    private:
};
}

#endif /* !I_CAMERA_BUILDER_H */
