/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ICamera
*/

#ifndef I_CAMERA_H
#define I_CAMERA_H
#include <ISceneObject.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <Ray.hpp>

namespace Camera
{
class ICamera : public Raytracer::ISceneObject {
    public:
        virtual ~ICamera() {};
        virtual void setupRays(sf::Image &_viewport, sf::Vector2u _dim) = 0;
        bool primitiveCollision(Math::Vector photon_dir,
                                        std::shared_ptr<Math::Point3d> hitPos) override
        {
            return false;
        }
        void setupCamera(sf::Image &viewport) override
        {
            setupRays(viewport, viewport.getSize());
        }
        void renderScene(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy) override
        {
            for (Ray curRay : ray) {
                curRay.update(m_hierarchy);
            }
        }

        Math::Point3d dirVect;
        double focalDist = 1.0;
        sf::Vector2u m_res;
        double m_fov = 0;
        std::vector<Ray> ray;


    protected:
    private:
};
}

#endif /* !I_CAMERA_H */
