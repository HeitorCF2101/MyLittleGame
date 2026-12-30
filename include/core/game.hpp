#pragma once

#include <iostream>
#include <string>
#include <variant>

#include "types/actions/heal.hpp"
#include "types/actions/attack.hpp"
#include "types/character.hpp"

using ActionChoice = std::variant<Attack, Heal>;

class Game {
    public:
        bool isRunning = false;

        Game() = default;
        ~Game() = default;

        void startGame();

    private:

        void displayMenu();
        void displayCharacterStats(const Character &character);

        ActionChoice chooseAction(const Character &attacker);
        Attack chooseAttack(const Character &attacker, Attack p_attack_list[]);
        Heal chooseHeal(const Character &attacker, Heal p_heal);

    public:
        void handlePlayerTurn(Character &attacker, Character &defender);
};