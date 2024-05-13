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
#include <Color.hpp>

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
        Material::Color color;
        int max_bounce = 3;
        double dist = INFINITY;
        Raytracer::ISceneObject *hitSO;
        void update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        void collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        Material::Color addAmbientLight(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);

    protected:
    private:
};

inline Material::Color Photon::addAmbientLight(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Raytracer::ISceneObject *so = nullptr;
    std::string so_name;
    Material::Color incomingLight(0);
    Material::Color rayColor(1);

    for (auto curSO : sceneObjects) {
        so = (*curSO.second.get());
        so_name = curSO.first;
        if (so->soType == "Light" && so_name.find("AmbientLight") != so_name.npos) {
            Material::Color emittedLight(0);
            printf("AL 0\n");
            emittedLight = so->emissionColor() * so->emissionStrength();
            printf("AL 1\n");
            incomingLight += emittedLight * rayColor;
            printf("AL 2\n");
            rayColor *= so->getPointColor({0, 0, 0});
        }
    }
    return incomingLight;
}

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
    Material::Color incomingLight(0);
    Material::Color rayColor(1);

    for (int i = 0; i < max_bounce; i++) {
        collision(sceneObjects);
        if (hitSO) {
            printf("Photon Hit\n");
            //update photon color;
            //;
        } else {
            printf("Photon in void\n");
            incomingLight += addAmbientLight(sceneObjects) * rayColor;
            break;
        }
    }
    color = incomingLight;
}

#endif /* !PHOTON_H */
