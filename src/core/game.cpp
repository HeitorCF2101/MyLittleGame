#include "core/game.hpp"
#include "core/file_handler.hpp"

#include "types/character.hpp"

#include "third_party/json.hpp"

using json = nlohmann::json;

static Attack attack_list[];

void Game::startGame() {
    isRunning = true;
    std::cout << "Welcome to the Turn-Based Combat Game!" << std::endl;

    json attackJson = FileHandler::loadJsonFromFile("data/attacks.json");
    attack_list[0] = FileHandler::CreateAttackFromJson(attackJson.at("attack_1"));
    attack_list[1] = FileHandler::CreateAttackFromJson(attackJson.at("attack_2"));
    attack_list[2] = FileHandler::CreateAttackFromJson(attackJson.at("attack_3"));
    attack_list[3] = FileHandler::CreateAttackFromJson(attackJson.at("attack_4"));
    attack_list[4] = FileHandler::CreateAttackFromJson(attackJson.at("attack_5"));
    attack_list[5] = FileHandler::CreateAttackFromJson(attackJson.at("attack_6"));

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

Attack Game::chooseAttack(const Character &attacker, Attack p_attack_list[]) {

    std::cout << attacker.name << ", choose your attack:" << std::endl;

    for (int i = 0; i < 3; ++i) {
        std::cout << i + 1 << ". " << p_attack_list[i].name << " (Damage: " << p_attack_list[i].damage << ", Accuracy: " << p_attack_list[i].accuracy << "%)" << std::endl;
    }

    int choice = 0;

    while (choice < 1 || choice > 3) {
        std::cout << "Enter the number of your attack choice (1-3): ";
        std::cin >> choice;
        if (choice < 1 || choice > 3) {
            std::cout << "Invalid choice. Please choose a number between 1 and 3." << std::endl;
        }
        else {
            return p_attack_list[choice - 1];
        }
    }

    return {}; // Return an empty attack if no valid choice is made (should not happen)

}

void Game::handlePlayerTurn(Character &attacker, Character &defender) {
    if (!attacker.isAlive() || !defender.isAlive()) {
        std::cout << "Game Over!" << std::endl;
        return;
    }

    displayCharacterStats(attacker);
    displayCharacterStats(defender);

    std::cout << attacker.name << "'s turn. Choose an attack:" << std::endl;

    attacker.attack(defender, chooseAttack(attacker, attack_list));
}

void Game::displayCharacterStats(const Character &character) {
    std::cout << character.name << " - Health: " << character.health << std::endl;
}
