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
#include <SFML/Graphics.hpp>
#include <Ray.hpp>

namespace Camera
{
class ICamera : public Raytracer::ISceneObject {
    public:
        virtual ~ICamera() {};

        Math::Point3d dirVect;
        double focalDist = 1.0;
        sf::Vector2u m_res;
        double m_fov = 0;
        std::vector<Ray> ray;


    protected:
    private:
};
}

#endif /* !I_CAMERA_H */
