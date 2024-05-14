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
#include <time.h>
#include <chrono>
#include <unistd.h>
#include <random>


class Photon {
    public:
        Photon(Math::Point3d _o, Math::Point3d _dir)
        {
            origin = _o;
            direction = _dir;
            randseed = randValue(randseed);
            std::cout << "uuid: " << randseed << std::endl;
        }
        ~Photon() {};
        size_t randseed = 1;
        Math::Point3d origin;
        Math::Point3d direction;
        Material::Color color;
        Material::Color objColor;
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

inline double Photon::randValue(size_t& _seed)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);
    int random_number = dis(gen);
    _seed = _seed * random_number;
    return _seed / 4294967295.0 * sign(_seed);
}

inline int Photon::sign(double x) {
    return (x > 0) - (x < 0);
}

inline Math::Point3d Photon::randomHemisphereDiretion(Math::Vector normal)
{
    Math::Vector dir = randomDirection(this->randseed);
    return sign(dot(normal.direction, dir.direction)) * dir.direction;
}

inline double Photon::randomValueNormalDistribution(size_t _seed)
{
    double theta = 2 * Math::pi * randValue(_seed);
    double rho = std::sqrt(2 * std::log(randValue(_seed)));
    return rho * std::cos(theta);
}

inline Math::Vector Photon::randomDirection(size_t _seed)
{
    Math::Point3d point(0);

    point.x = randomValueNormalDistribution(_seed);
    point.y = randomValueNormalDistribution(_seed);
    point.z = randomValueNormalDistribution(_seed);
    Math::Point3d _point(point - this->origin);
    _point /= _point.length();
    return Math::Vector(this->origin, _point);
}


inline Material::Color Photon::addAmbientLight(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Raytracer::ISceneObject *so = nullptr;
    std::string so_name;
    Material::Color incomingLight(objColor);
    Material::Color rayColor(1);

    for (auto curSO : sceneObjects) {
        so = (*curSO.second.get());
        so_name = curSO.first;
        if (so->soType == "Light" && so_name.find("AmbientLight") != so_name.npos) {
            Material::Color emittedLight(0);
            emittedLight = so->emissionColor() * so->emissionStrength();
            incomingLight += emittedLight * rayColor;
        }
    }
    return incomingLight;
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

inline Material::Color Photon::illumination(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>> _so;
    Material::Color incomingLight(objColor);
    Material::Color rayColor(1);

    for (auto it = sceneObjects.begin(); it != sceneObjects.end(); it++) {
        _so = *it;
        if (_so.first.find("AmbientLight") != std::string::npos) {
            continue;
        }
        if ((*_so.second)->illuminates(std::shared_ptr<Math::Point3d>(new Math::Point3d(origin)), _so, sceneObjects)) {
            std::cout << "Source " << _so.first << "illuminate photon" << std::endl;
            Material::Color emittedLight(0);
            emittedLight = (*_so.second)->getEffect(((*_so.second)->transform.position - origin).length());//(*_so.second)->emissionColor() * (*_so.second)->emissionStrength();
            incomingLight += emittedLight;
        }
    }
    return incomingLight;
}

inline void Photon::update(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> sceneObjects)
{
    Material::Color incomingLight(0);
    Material::Color rayColor(1);

    for (int i = 0; i < max_bounce; i++) {
        hitPoint = collision(sceneObjects);
        if (hitSO) {
            printf("Photon Collided:\n");
            origin = hitPoint;
            direction = randomHemisphereDiretion(hitSO->getNormal());
            std::cout << "new_dir: " << direction << std::endl;
            Material::Color emittedLight(0);
            objColor = incomingLight;
            emittedLight = illumination(sceneObjects);
            incomingLight += emittedLight * rayColor;
            rayColor *= hitSO->getPointColor(hitPoint);
        } else {
            printf("Photon in void:\n");
            std::cout << "rayC: " << rayColor << std::endl;
            incomingLight += addAmbientLight(sceneObjects) * rayColor;
            break;
        }
    }
    color = incomingLight;
    std::cout << "Photon update: " << color << std::endl;
}

#endif /* !PHOTON_H */
