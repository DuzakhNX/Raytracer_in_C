/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DefCamera.hpp
*/

#ifndef DEF_CAMERA_H
#define DEF_CAMERA_H
#include <ICamera.hpp>
#include <ICameraBuilder.hpp>
#include <SFML/Graphics.hpp>
#include <Ray.hpp>
#include <Vector3d.hpp>
#include <Color.hpp>

namespace Camera
{
class DefCamera : public Camera::ICamera {
    public:
        DefCamera();
        DefCamera(sf::Image _viewport, sf::Vector2u _dim);
        ~DefCamera();
        void setupRays(sf::Image &_viewport, sf::Vector2u _dim) override;
        void renderScene(std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>> m_hierarchy) override;
        bool collideWith(std::shared_ptr<Math::Vector>, std::shared_ptr<Math::Point3d>) override
        {
            return false;
        }
        Math::Vector getNormal(Math::Point3d) override
        {
            return Math::Vector(transform.position, transform.direction);
        }
        double getSmoothness() override
        {
            return 0;
        }
        Material::Color getEffect(double dist) override
        {
            return Material::Color(1, 1, 1, 1);
        }
        bool illuminates(std::shared_ptr<Math::Point3d>, std::pair<std::string, std::shared_ptr<Raytracer::ISceneObject*>>& _so,
                                 std::map<std::string, std::shared_ptr<Raytracer::ISceneObject*>>&) override
        {
            return false;
        }
        double emissionStrength() override
        {
            return 0;
        }
        Material::Color emissionColor() override
        {
            return Material::Color(1);
        }
        Material::Color getPointColor(Math::Point3d) override
        {
            return Material::Color(1);
        }


    protected:
    private:
};
}

#endif /* !DEF_CAMERA_H */
