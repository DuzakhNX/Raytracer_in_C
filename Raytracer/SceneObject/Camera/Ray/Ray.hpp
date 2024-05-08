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
        std::vector<Photon> photon;
        sf::Color color;
        std::vector<Pixel*> pixel;
        int max_photons = 2;
        void update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects);
        void updateRayPixels();

    protected:
    private:
};

Ray::Ray(Math::Point3d _o, Math::Point3d _dir)
{
    origin = _o;
    direction = _dir;
}

Ray::~Ray()
{
    ;
}

void Ray::update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects)
{
    for (int i = 0; i < max_photons; i++) {
        photon[i].update(sceneObjects);
        color += photon[i].color;
    }
}

void Ray::updateRayPixels()
{
    int nbr_of_pixels;

    nbr_of_pixels = pixel.size();
    for (int i = 0; i < nbr_of_pixels; i++) {
        pixel[i]->color = this->color;
    }
}

#endif /* !RAY_H */
