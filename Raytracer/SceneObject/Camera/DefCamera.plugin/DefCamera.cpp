/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCamera.cpp
*/

#include <DefCamera.hpp>

Camera::DefCamera::DefCamera()
{
}

Camera::DefCamera::DefCamera(sf::Image _viewport, sf::Vector2u _dim)
{
    setupRays(_viewport, _dim);
}

void Camera::DefCamera::setupRays(sf::Image _viewport, sf::Vector2u _dim)
{
    sf::Vector2u pixArea;

    pixArea.x = _dim.x / m_res.x;
    pixArea.y = _dim.y / m_res.y;
    dirVect = {1,0,0};
    if (pixArea.x < 1) {
        pixArea.x = 1;
    }
    if (pixArea.y < 1) {
        pixArea.y = 1;
    }
    for (int h = 0; h < m_res.y; h++) {
        for (int w = 0; w < m_res.x; w++) {
            Ray new_ray(transform.position, dirVect);
            sf::IntRect view_rect = {w,
                                     h,
                                     (int)m_res.x,
                                     (int)m_res.y};
            new_ray.setAngle(view_rect, pixArea, m_fov);
            ray.push_back(new_ray);
        }
    }
}

Camera::DefCamera::~DefCamera()
{
}

extern "C" std::string get_SOType()
{
    return "Camera";
}
