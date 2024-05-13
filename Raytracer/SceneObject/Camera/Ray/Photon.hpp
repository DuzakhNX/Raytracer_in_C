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
        double dist = INFINITY;
        Raytracer::ISceneObject *hitSO;
        void update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        void collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);

    protected:
    private:
};

inline void Photon::collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Raytracer::ISceneObject *so = nullptr;
    bool didHit;
    double newDist = 0;
    std::shared_ptr<Math::Point3d> hitPoint(new Math::Point3d());
    std::shared_ptr<Math::Vector> photonDir(new Math::Vector(origin, direction));

    dist = INFINITY;
    hitSO = nullptr;
    for (auto curSO : sceneObjects) {
        so = (*curSO.second.get());
        if (so->soType == "Primitive") {
            didHit = so->collideWith(photonDir, hitPoint);
            if (didHit && (newDist = (*hitPoint - origin).length()) < dist) {
                dist = newDist;
                hitSO = so;
            }
        }
    }
}

inline void Photon::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    // incomingLight = 0;
    // rayColor = 1;
    for (int i = 0; i < max_bounce; i++) {
        collision(sceneObjects);
        if (hitSO) {
            printf("Photon Hit\n");
            //update photon color;
            //;
        } else {
            printf("Photon in void\n");
            //addAmbientLight();
            break;
        }
    }
    //return inComingLight;
}

#endif /* !PHOTON_H */
