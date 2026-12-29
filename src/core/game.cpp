#include "core/game.hpp"

#include "types/character.hpp"

void Game::startGame() {
    isRunning = true;
    std::cout << "Welcome to the Turn-Based Combat Game!" << std::endl;
    displayMenu();
}

void Game::displayMenu() {
    system("clear"); // Clear the console screen (works on Unix-like systems)
    std::cout << "1. Start Game" << std::endl;
    std::cout << "2. Exit" << std::endl;

    int choice;
    std::cin >> choice;

    switch (choice) {
        case 1:
            std::cout << "Starting the game..." << std::endl;
            break;
        case 2:
            std::cout << "Exiting the game." << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
            displayMenu();
            break;
    }
}

Attack Game::chooseAttack(const Character &attacker) {
    // For simplicity, we will use a single attack for now
    return {"Basic Attack", 10, 80}; // Example attack
}

void Game::handlePlayerTurn(Character &attacker, Character &defender) {
    if (!attacker.isAlive() || !defender.isAlive()) {
        std::cout << "Game Over!" << std::endl;
        return;
    }

    displayCharacterStats(attacker);
    displayCharacterStats(defender);

    std::cout << attacker.name << "'s turn. Choose an attack:" << std::endl;

    attacker.attack(defender, chooseAttack(attacker));
}

void Game::displayCharacterStats(const Character &character) {
    std::cout << character.name << " - Health: " << character.health << std::endl;
}
