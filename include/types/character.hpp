#pragma once

#include <iostream>
#include <string>
#include <thread>

#include "types/actions/attack.hpp"
#include "types/actions/heal.hpp"

class Character {
    public:
        std::string name;
        std::string sprite;
        int health;

        Character(const std::string &characterName, const std::string &characterSprite, int characterHealth);
        Character() = default;

        ~Character() = default;
        
        void renderCharacter();

        const bool isAlive();

        void attack(Character &target, const Attack &attack);

        void takeDamage(int damage);

        void heal(int amount);
};