/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** BaseMenu.cpp - Implémentation de la classe de base pour les menus
*/

#include "../../../include/Gameplay/Menus/BaseMenu.hpp"
#include <iostream>

BaseMenu::BaseMenu(unsigned int width, unsigned int height) : _window_width(width), _window_height(height)
{
    loadFont();
}

void BaseMenu::loadFont()
{
    if (!_arial.loadFromFile("assets/font/arial.ttf")) {
        std::cerr << "Erreur: Impossible de charger arial.ttf" << std::endl;
    }
    if (!_retro.loadFromFile("assets/font/retro_gaming.ttf")) {
        std::cerr << "Erreur: Impossible de charger retro.ttf" << std::endl;
    }
}
