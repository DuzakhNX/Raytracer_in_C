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
        std::vector<Photon> photon;
        sf::Color color;
        std::vector<Pixel> pixel;
        int max_photons = 2;
        void update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects);
        void updateRayPixels();
        void setAngle(sf::IntRect cam_rect, sf::Vector2u pixArea, double _fov);
        void setPixels(sf::Vector2u pixArea, int width, int height);
        void setPixelsColor(sf::Image &_viewport, int w, int h);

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

inline void Ray::update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects)
{
    for (int i = 0; i < max_photons; i++) {
        photon[i].update(sceneObjects);
        color += photon[i].color;
    }
}

inline void Ray::updateRayPixels()
{
    int nbr_of_pixels;

    nbr_of_pixels = pixel.size();
    for (int i = 0; i < nbr_of_pixels; i++) {
        pixel[i].color = this->color;
    }
}

inline void Ray::setAngle(sf::IntRect cam_rect, sf::Vector2u pixArea, double _fov)
{
    Math::Point3d ray00_loc((double)cam_rect.width / 2, (double)cam_rect.height / 2, Math::Point3d::backward.z);
    Math::Point3d rayXY((double)(cam_rect.left + (pixArea.x / 2)) / cam_rect.width,
                        (double)(cam_rect.top + (pixArea.y / 2)) / cam_rect.height,
                        Math::Point3d::backward.z);

    /*
    if (cam_rect.left < cam_rect.width / 2) {
        rayXY.x *= -1;
    }
    if (cam_rect.top < cam_rect.height / 2) {
        rayXY.y *= 1;
    }
    */
    std::cout << rayXY << ' ';
    rayXY.x = (2 * rayXY.x) - 1;
    rayXY.y = 1 - (2 * rayXY.y);
    screenPos = ray00_loc + rayXY;
    direction = screenPos - origin;
    std::cout << screenPos << ' ' << direction << ' ' << std::endl;
}

inline void Ray::setPixels(sf::Vector2u pixArea, int width, int height)
{
    for (int h = height * pixArea.y; h <= pixArea.y * (height + 1); h++) {
        for (int w = width * pixArea.x; w <= pixArea.x * (width + 1); w++) {
            auto new_pix = Pixel(w, h);
            auto col = sqrt(pow(screenPos.x, 2) + pow(screenPos.y, 2));
            new_pix.color.r = col;
            new_pix.color.g = col;
            new_pix.color.b = col;
            new_pix.color.a = 255;
            pixel.push_back(new_pix);
        }
    }
}

inline void Ray::setPixelsColor(sf::Image &_viewport, int w, int h)
{
    for (Pixel pix : pixel) {
        _viewport.setPixel(pix.pos.x, pix.pos.y, pix.color);
    }
}

#endif /* !RAY_H */
