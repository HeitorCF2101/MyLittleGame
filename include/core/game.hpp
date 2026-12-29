#pragma once

#include <iostream>
#include <string>

#include "types/character.hpp"
#include "types/attack.hpp"

class Game {
    public:
        bool isRunning = false;

        Game() = default;
        ~Game() = default;

        void startGame();

    private:

        void displayMenu();
        void displayCharacterStats(const Character &character);

        Attack chooseAttack(const Character &attacker, Attack p_attack_list[]);

    public:
        void handlePlayerTurn(Character &attacker, Character &defender);
};