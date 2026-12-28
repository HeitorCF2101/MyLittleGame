#pragma once

#include <iostream>
#include <string>

#include "third_party/json.hpp"

#include "types/character.hpp"
#include "types/attack.hpp"

class Game {
    public:
        Game();
        ~Game() = default;

        void startGame();

    private:
        Character player1;
        Character player2;

        void displayMenu();
        void handlePlayerTurn(Character &attacker, Character &defender);
        void displayCharacterStats(const Character &character);
};