/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** main.cpp
*/

#include <Engine.hpp>

int main(int ac, char **av)
{
    if (ac == 2 && std::string(av[1]) == "--help") {
        //displayFileContent();
        std::cout << "USAGE:" << std::endl;
        return 0;
    } else if (false/*invalid_arg(ac, av)*/) {
        return 84;
    } else {
        Raytracer::Engine engine(av[1]);
        engine.run();
        return 0;
    }
}
