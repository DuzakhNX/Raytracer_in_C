/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ICamera
*/

#ifndef I_CAMERA_H
#define I_CAMERA_H
#include <ISceneObject.hpp>
#include <SFML/System.hpp>

namespace Camera
{
class ICamera : public Raytracer::ISceneObject {
    public:
        virtual ~ICamera() {};
        sf::Vector2u m_res;
        double m_fov = 0;

    protected:
    private:
};
}

#endif /* !I_CAMERA_H */
