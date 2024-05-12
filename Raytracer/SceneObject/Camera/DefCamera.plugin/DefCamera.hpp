/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCamera.hpp
*/

#ifndef DEF_CAMERA_H
#define DEF_CAMERA_H
#include <ICamera.hpp>
#include <ICameraBuilder.hpp>
#include <SFML/Graphics.hpp>
#include <Ray.hpp>
#include <Vector3d.hpp>

namespace Camera
{
class DefCamera : public Camera::ICamera {
    public:
        DefCamera();
        DefCamera(sf::Image _viewport, sf::Vector2u _dim);
        ~DefCamera();
        void setupRays(sf::Image &_viewport, sf::Vector2u _dim) override;
        std::vector<Ray> ray;

    protected:
    private:
};
}

#endif /* !DEF_CAMERA_H */
