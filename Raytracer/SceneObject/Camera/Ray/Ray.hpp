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
        std::vector<Pixel*> pixel;
        int max_photons = 2;
        void update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects);
        void updateRayPixels();
        void setAngle(sf::IntRect view_rect, sf::Vector2u pixArea, double _fov);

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
        pixel[i]->color = this->color;
    }
}

inline void Ray::setAngle(sf::IntRect view_rect, sf::Vector2u pixArea, double _fov)
{
    Math::Point3d ray00_loc((double)pixArea.x / 2, (double)pixArea.y / 2, Math::Point3d::forward.z);
    Math::Point3d rayXY((double)(view_rect.left * pixArea.x), (double)(view_rect.top * pixArea.y), Math::Point3d::forward.z);

    screenPos = ray00_loc + rayXY;
    direction = screenPos - origin;
}

#endif /* !RAY_H */
