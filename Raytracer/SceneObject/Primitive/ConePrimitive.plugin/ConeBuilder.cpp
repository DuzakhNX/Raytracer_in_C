/*
** EPITECH PROJECT, 2024
** Epitech OOP Module
** File description:
** Classe de gestion des builds des cylindres
*/

#include "ConeBuilder.hpp"

extern "C"
{
    Primitive::IPrimitiveBuilder *get_Builder()
    {
        return new Primitive::ConeBuilder;;
    }
}
