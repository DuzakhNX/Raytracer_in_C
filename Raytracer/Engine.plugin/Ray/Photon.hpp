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
#include <unistd.h>
#include <fstream>

class Photon {
    public:
        Photon(Math::Point3d _o, Math::Point3d _dir)
        {
            origin = _o;
            direction = _dir;
        }
        ~Photon() {};
        Math::Point3d origin;
        Math::Point3d direction;
        Material::Color color;
        int max_bounce = 3;
        double dist = INFINITY;
        Raytracer::ISceneObject *hitSO;
        Math::Point3d hitPoint;
        void update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);

        Math::Point3d collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        Material::Color addAmbientLight(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);
        Material::Color illumination(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects);

        Math::Vector randomDirection(size_t _seed);
        double randomValueNormalDistribution(size_t _seed);
        Math::Point3d randomHemisphereDiretion(Math::Vector);
        int sign(double x);
        double randValue(size_t& _seed);


    protected:
    private:
};

inline int Photon::sign(double x) {
    return (x > 0) - (x < 0);
}

inline Math::Point3d Photon::collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Raytracer::ISceneObject *so = nullptr;
    bool didHit;
    double newDist = 0;
    std::shared_ptr<Math::Point3d> _hitPoint(new Math::Point3d());
    std::shared_ptr<Math::Vector> photonDir(new Math::Vector(origin, direction));

    dist = INFINITY;
    hitSO = nullptr;
    for (auto curSO : sceneObjects) {
        so = (*curSO.second.get());
        if (so->soType == "Primitive") {
            didHit = so->collideWith(photonDir, _hitPoint);
            if (didHit && (newDist = (*_hitPoint - origin).length()) < dist) {
                dist = newDist;
                hitSO = so;
            }
        }
    }
    return *_hitPoint;
}

inline Material::Color Photon::addAmbientLight(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Raytracer::ISceneObject *so = nullptr;
    std::string so_name;
    Material::Color incomingLight(0);

    for (auto curSO : sceneObjects) {
        so = (*curSO.second.get());
        so_name = curSO.first;
        if (so->soType == "Light" && so_name.find("AmbientLight") != so_name.npos) {
            Material::Color emittedLight(0);
            emittedLight = so->emissionColor() * so->emissionStrength();
            incomingLight += emittedLight;
        }
    }
    return incomingLight;
}

inline Material::Color Photon::illumination(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    return Material::Color();
}

inline void Photon::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Material::Color rayColor(1);

    for (int i = 0; i < max_bounce; i++) {
        hitPoint = collision(sceneObjects);
        if (hitSO) {
            rayColor = hitPoint.normalize();
            rayColor = (Material::Color){(double)(rayColor.r > 0 ? rayColor.r : 0),
                                         (double)(rayColor.g > 0 ? rayColor.g : 0),
                                         (double)(rayColor.b > 0 ? rayColor.b : 0), 1};
            std::cout << rayColor << std::endl;
            rayColor = hitSO->getPointColor(0);
            break;
        } else {
            rayColor *= addAmbientLight(sceneObjects);
            break;
        }
    }
    color = rayColor;
}

#endif /* !PHOTON_H */
