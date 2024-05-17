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
        bool unique_collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects,
                              std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>> targetSO,
                              Math::Point3d phoToLi);

        int sign(double x);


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

inline bool Photon::unique_collision(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects,
                                     std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>> targetSO,
                                     Math::Point3d phoToLi)
{
    bool didHit;
    double newDist = phoToLi.length();
    std::string _targerSO = targetSO.first;
    std::shared_ptr<Math::Point3d> _hitPoint(new Math::Point3d());
    std::shared_ptr<Math::Vector> photonDir(new Math::Vector(origin, phoToLi));

    for (auto curSO : sceneObjects) {
        if (curSO.first == _targerSO || (*curSO.second)->soType != "Primitive") {
            continue;
        }
        Math::Point3d phoToCurSO = (*curSO.second)->transform.position - origin;
        if (dot(phoToLi.normalize(), phoToCurSO.normalize()) > 0) {
            didHit = (*curSO.second)->collideWith(photonDir, _hitPoint);
            double tempDist = 0;
            if (didHit) {
                newDist = ((tempDist = (*_hitPoint - origin).length()) < newDist ? tempDist : newDist);
                _targerSO = curSO.first;
            }
        }
    }
    if (_targerSO != targetSO.first) {
        return false;
    }
    return true;
}

inline Material::Color Photon::illumination(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Material::Color emittedLight(0);
    Material::Color lightEffect(0);
    double smoothness = 0;
    if (hitSO->emissionStrength() > 0) {
        return hitSO->emissionColor();
    }
    for (auto it = sceneObjects.begin(); it != sceneObjects.end(); it++) {
        if ((*it->second) == hitSO || (*it->second)->soType != "Primitive") {
            continue;
        }
        if ((*it->second)->emissionStrength() > 0) {
            Math::Point3d hpNormal_dir = hitSO->getNormal(hitPoint).direction;
            Math::Point3d lightPos = (*it->second)->transform.position;
            Math::Point3d phoToLi_dir = (lightPos - origin).normalize();
            double cosin_light = std::min(dot(phoToLi_dir, hpNormal_dir), 1.0);
            if (cosin_light > 0 && unique_collision(sceneObjects, *it, (lightPos - origin))) {
                smoothness = hitSO->getSmoothness();
                lightEffect = (*it->second)->getEffect((lightPos - origin).length());
                emittedLight += smoothness * lightEffect * cosin_light;
            }
        }
    }
    return emittedLight;
}

inline void Photon::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Material::Color incomingLight(0);
    Material::Color rayColor(1);

    for (int i = 0; i < max_bounce; i++) {
        hitPoint = collision(sceneObjects);
        if (hitSO) {
            origin = hitPoint;
            incomingLight += illumination(sceneObjects) * rayColor;
            rayColor *= hitSO->getPointColor(hitPoint);
            break;
        } else {
            break;
        }
    }
    color = incomingLight + (addAmbientLight(sceneObjects) * rayColor);
    color.min(1.0);
}

#endif /* !PHOTON_H */
