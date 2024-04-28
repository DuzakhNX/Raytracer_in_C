/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCamera.hpp
*/

#ifndef DEF_CAMERA_H
#define DEF_CAMERA_H
#include <ICamera.hpp>

namespace Camera
{
class DefCamera : public Camera::ICamera {
    public:
        DefCamera();
        ~DefCamera();

    protected:
    private:
};
}

#endif /* !DEF_CAMERA_H */
