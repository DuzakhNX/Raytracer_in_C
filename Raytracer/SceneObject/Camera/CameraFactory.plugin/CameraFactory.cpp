/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** CameraFactory.cpp
*/

#include <CameraFactory.hpp>

Camera::CameraFactory::CameraFactory()
{
    ;
}

Camera::CameraFactory::~CameraFactory()
{
    ;
}

std::shared_ptr<Raytracer::ISceneObject *>
Camera::CameraFactory::create(Parser::IParser *parser, Raytracer::IDlLoader *plugins)
{
    Raytracer::ISceneObject *so_ptr = nullptr;
    std::shared_ptr<Raytracer::ISceneObject *> so_shared_ptr;
    Camera::CameraDirector cameraDirector;
    std::shared_ptr<Camera::ICameraBuilder *> builder;
    Camera::ICameraBuilder *(*get_Builder) () = nullptr;

    get_Builder = (Camera::ICameraBuilder *(*) ())
                  plugins->getPluginSym(parser->getPluginName(), "get_Builder");
    builder = std::make_shared<Camera::ICameraBuilder *>(get_Builder());
    cameraDirector.assignCameraBuilder(builder);
    cameraDirector.buildCamera(parser);
    so_ptr = (*builder.get())->getCamera();
    so_shared_ptr = std::make_shared<Raytracer::ISceneObject *>(so_ptr);
    (*so_shared_ptr.get())->soType = "Camera";
    return so_shared_ptr;
}

extern "C" {
Raytracer::ISceneObjectFactory *get_Factory()
{
    return new Camera::CameraFactory;
}
}
