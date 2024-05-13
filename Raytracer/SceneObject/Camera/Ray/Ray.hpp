/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Ray.hpp
*/

#ifndef RAY_H
#define RAY_H
#include <vector>
#include <map>
#include <Point3d.hpp>
#include <Photon.hpp>
#include <Pixel.hpp>
#include <ISceneObject.hpp>

class Ray {
    public:
        Ray(Math::Point3d _o, Math::Point3d _dir);
        ~Ray();
        Math::Point3d origin;
        Math::Point3d direction;
        Math::Point3d screenPos;
        Material::Color color;
        std::vector<Pixel> pixel;
        sf::Image* m_viewport;
        int max_photons = 2;
        void update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        void updateRayPixels();
        void setAngle(sf::IntRect cam_rect, double focalDist, double _fov);
        void setPixels(sf::Vector2u pixArea, int width, int height);
        void setPixelsColor(sf::Image *_viewport);

    protected:
    private:
};

inline Ray::Ray(Math::Point3d _o, Math::Point3d _dir)
{
    origin = _o;
    direction = _dir;
    color = {0, 0, 0, 0};
}

inline Ray::~Ray()
{
    ;
}

inline void Ray::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    for (int i = 0; i < max_photons; i++) {
        Photon aphoton(origin, direction);
        aphoton.update(sceneObjects);
        std::cout << aphoton.color << std::endl;
        color += aphoton.color;
    }
    color /= max_photons;
    updateRayPixels();
    setPixelsColor(m_viewport);
    printf("\n");
}

inline void Ray::updateRayPixels()
{
    int nbr_of_pixels;

    nbr_of_pixels = pixel.size();
    for (int i = 0; i < nbr_of_pixels; i++) {
        sf::Color rayColor;
        color.denorm(rayColor);
        pixel[i].color = rayColor;
    }
}

inline void Ray::setAngle(sf::IntRect cam_rect, double focalDist, double _fov)
{
    auto theta = _fov * (Math::pi / 180);
    auto h = tan(theta/2);
    auto viewport_height = 2 * h * focalDist;
    auto viewport_width = viewport_height * (double(cam_rect.width)/cam_rect.height);
    Vector3d w = unit_vector((origin - Math::Point3d::backward));
    Vector3d u = unit_vector(cross(Math::Point3d::up, w));
    Vector3d v = cross(w, u);
    Math::Point3d viewport_u = viewport_width * u;
    Math::Point3d viewport_v = viewport_height * (-1 * v);
    Math::Point3d pixel_delta_u = viewport_u / (cam_rect.width);
    Math::Point3d pixel_delta_v = viewport_v / (cam_rect.height);
    Math::Point3d viewport_upper_left = origin - Math::Point3d(0, 0, 1.0) - (viewport_u / 2) - (viewport_v / 2); 
    Math::Point3d pixel00_loc = viewport_upper_left + (0.5 * (pixel_delta_u + pixel_delta_v)) ;

    screenPos = pixel00_loc + (cam_rect.left * pixel_delta_u) + (cam_rect.top * pixel_delta_v);
    direction = screenPos - origin;
}

inline void Ray::setPixels(sf::Vector2u pixArea, int width, int height)
{
    double col;

    col = direction.length() * 255;
    for (int h = height * pixArea.y; h <= pixArea.y * (height + 1); h++) {
        for (int w = width * pixArea.x; w <= pixArea.x * (width + 1); w++) {
            auto new_pix = Pixel(w, h);
            new_pix.color.r = col;
            new_pix.color.g = col;
            new_pix.color.b = col;
            new_pix.color.a = 255;
            pixel.push_back(new_pix);
        }
    }
}

inline void Ray::setPixelsColor(sf::Image *_viewport)
{
    for (Pixel pix : pixel) {
        _viewport->setPixel(pix.pos.x, pix.pos.y, pix.color);
    }
}

#endif /* !RAY_H */
