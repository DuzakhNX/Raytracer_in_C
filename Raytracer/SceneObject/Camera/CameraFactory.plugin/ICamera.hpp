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

namespace Camera
{
class ICamera : public Raytracer::ISceneObject {
    public:
        virtual ~ICamera() {};
        virtual void setupRays(sf::Image &_viewport, sf::Vector2u _dim) = 0;
        void setupCamera(sf::Image &viewport) override
        {
            setupRays(viewport, viewport.getSize());
        }

        Math::Point3d dirVect;
        double focalDist = 1.0;
        sf::Vector2u m_res;
        double m_fov = 0;

    protected:
    private:
};
}

#endif /* !I_CAMERA_H */
