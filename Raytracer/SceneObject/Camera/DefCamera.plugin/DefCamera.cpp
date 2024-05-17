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

void Camera::DefCamera::setupRays(sf::Image &_viewport, sf::Vector2u _dim)
{
    sf::Vector2u pixArea;

    pixArea.x = _dim.x / m_res.x;
    pixArea.y = _dim.y / m_res.y;
    dirVect = {1,0,0};
    if (pixArea.x < 1) {
        pixArea.x = 1;
        m_res.x = _dim.x;
    }
    if (pixArea.y < 1) {
        pixArea.y = 1;
        m_res.y = _dim.y;
    }
    for (int h = 0; h < m_res.y; h++) {
        //printf("height[%d]\n", h + 1);
        for (int w = 0; w < m_res.x; w++) {
            //printf("    pixel[%d][%d] ", h + 1, w + 1);
            Ray new_ray(transform.position, dirVect);
            sf::IntRect cam_rect = {w,
                                    h,
                                    (int)m_res.x,
                                    (int)m_res.y};
            new_ray.setAngle(cam_rect,
                            (transform.position - (Math::Point3d::backward + transform.position)).length(),
                             m_fov);
            new_ray.setPixels(pixArea, w, h);
            new_ray.setPixelsColor(&(_viewport));;
            new_ray.m_viewport = &(_viewport);
            ray.push_back(new_ray);
        }
    }
}

void Camera::DefCamera::renderScene
    (std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy)
{
    size_t i = 0;
    size_t ray_nbr = ray.size();

    for (Ray curRay : ray) {
        curRay.update(m_hierarchy);;
        i++;
        std::clog << std::setprecision(std::to_string(m_res.x * m_res.y).size())
        << "Rays Left: " << ray_nbr - i << '\r' << std::flush;
    }
    std::cout << std::endl;
}

Camera::DefCamera::~DefCamera()
{
}

extern "C" std::string get_SOType()
{
    return "Camera";
}
