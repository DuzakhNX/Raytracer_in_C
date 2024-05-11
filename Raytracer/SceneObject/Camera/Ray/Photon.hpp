/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Photon.hpp
*/

#ifndef PHOTON_H
#define PHOTON_H
#include <Point3d.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <ISceneObject.hpp>

class Photon {
    public:
        Photon(Math::Point3d _o, Math::Point3d _dir)
        {
            origin = _o;
            direction = _dir;
        }
        ~Photon() {};
        double randSeed;
        Math::Point3d origin;
        Math::Point3d direction;
        sf::Color color;
        int max_bounce = 3;
        void update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects);

    protected:
    private:
};

inline void Photon::update(std::map<std::string, Raytracer::ISceneObject*> sceneObjects)
{
    // incomingLight = 0;
    // rayColor = 1;
    for (int i = 0; i < max_bounce; i++) {
        //this->dist = collision(sceneObjects);
        if (false/*this->dist*/) {
            //update photon color;
            //;
        } else {
            //addAmbientLight();
            break;
        }
    }
    //return inComingLight;
}

#endif /* !PHOTON_H */
