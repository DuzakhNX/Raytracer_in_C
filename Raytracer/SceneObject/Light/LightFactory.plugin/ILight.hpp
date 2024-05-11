/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ILight.hpp
*/

#ifndef I_LIGHT_H
#define I_LIGHT_H
#include <ISceneObject.hpp>
#include <IPrimitive.hpp>
#include <Point3d.hpp>
#include <Vector3d.hpp>
#include <Vector.hpp>

using namespace Math;

namespace Light
{
    class Color
    {
    public:
        int r, g, b;

        Color() : r(0), g(0), b(0) {}

        ~Color() {}

        Color(int r, int g, int b) : r(r), g(g), b(b)
        {
            clamp(r);
            clamp(g);
            clamp(b);
        }

    private:
        void clamp(int &val)
        {
            if (val > 255)
            {
                val = 255;
            }
            else if (val < 0)
            {
                val = 0;
            }
        }
    };

    class ILight : public Raytracer::ISceneObject
    {
    public:
        virtual ~ILight(){};
        virtual Color getLightColor() = 0;
        virtual Color getAmbientColor() = 0;
        virtual Vector3d getLightDirection(std::shared_ptr<Vector>) = 0;

    protected:
    private:
    };
}

#endif /* !I_LIGHT_H */
