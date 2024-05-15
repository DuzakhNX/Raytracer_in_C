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
    std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>> _so;
    Material::Color incomingLight(0);
    Material::Color rayColor(1);
    int i = 0;

    for (auto it = sceneObjects.begin(); it != sceneObjects.end(); it++) {
        _so = *it;
        if ((*_so.second)->soType != "Primitive") {
            continue;
        }
        printf("illuloop: %d\n", i++);
        Math::Point3d pho_to_light((*_so.second)->transform.position - origin);
            std::cout << "pho_light: " << pho_to_light.normalize() << " | " << hitSO->getNormal(hitPoint).direction << std::endl;

        double light_effect = dot(pho_to_light.normalize(), hitSO->getNormal(hitPoint).direction);
        if (0 <= light_effect && light_effect < 1) {
            light_effect = 0;
        }
        if (light_effect > 0 && hitSO->emissionStrength() <= 0) {
            Material::Color emittedLight(0);
            printf("illuminated PR\n");
            std::cout << light_effect << " " << hitSO->getPointColor(0) << std::endl;
            emittedLight = (*_so.second)->getEffect(((*_so.second)->transform.position - origin).normalize().length());
            incomingLight += (emittedLight * hitSO->getSmoothness()) * light_effect;
            incomingLight = incomingLight.normalize() * light_effect;
            std::cout << incomingLight << std::endl;
        }
        if (light_effect < 0 && hitSO->emissionStrength() <= 0) {
            printf("Shadowed PR\n");
            light_effect = 0;
            Material::Color emittedLight(0);
            emittedLight = (*_so.second)->getEffect(((*_so.second)->transform.position - origin).normalize().length());
        }
        if (light_effect <= 0 && hitSO == *_so.second.get() && hitSO->emissionStrength() > 0) {
            printf("illuminated LG\n");
            light_effect = 1;
            Material::Color emittedLight(0);
            emittedLight = (*_so.second)->getEffect(((*_so.second)->transform.position - origin).normalize().length());
            incomingLight += (emittedLight * hitSO->getSmoothness()).normalize() * light_effect;
            incomingLight = incomingLight.normalize();
        }
    }
    return incomingLight;
}

inline void Photon::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Material::Color rayColor(1);

    for (int i = 0; i < max_bounce; i++) {
        hitPoint = collision(sceneObjects);
        if (hitSO) {
            printf("Photon Collided:\n");
            origin = hitPoint;
            Material::Color emittedLight(0);
            emittedLight = illumination(sceneObjects);
            std::cout << "EM: " << emittedLight << std::endl;
            rayColor *= emittedLight;
            break;
        } else {
            printf("Photon in void:\n");
            rayColor *= addAmbientLight(sceneObjects);
            break;
        }
    }
    color = rayColor;
}

#endif /* !PHOTON_H */
