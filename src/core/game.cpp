#include "core/game.hpp"
#include "core/file_handler.hpp"

#include "third_party/json.hpp"

using json = nlohmann::json;

static Attack attack_list[6]; // Array to hold the attacks loaded from JSON
static Heal heal; // Variable to hold the heal loaded from JSON

void Game::startGame() {
    isRunning = true;
    std::cout << "Welcome to the Turn-Based Combat Game!" << std::endl;

    json attackJson = FileHandler::loadJsonFromFile("data/attacks.json");
    json healJson = FileHandler::loadJsonFromFile("data/heal.json");
    
    attack_list[0] = FileHandler::CreateAttackFromJson(attackJson.at("attack_1"));
    attack_list[1] = FileHandler::CreateAttackFromJson(attackJson.at("attack_2"));
    attack_list[2] = FileHandler::CreateAttackFromJson(attackJson.at("attack_3"));
    attack_list[3] = FileHandler::CreateAttackFromJson(attackJson.at("attack_4"));
    attack_list[4] = FileHandler::CreateAttackFromJson(attackJson.at("attack_5"));
    attack_list[5] = FileHandler::CreateAttackFromJson(attackJson.at("attack_6"));

    heal = FileHandler::CreateHealFromJson(healJson.at("heal"));

    displayMenu();
}

void Game::displayMenu() {
    system("clear"); // Clear the console screen (works on Unix-like systems)
    std::cout << "1. Start Game" << std::endl;
    std::cout << "2. Exit" << std::endl;

    int choice = 0;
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

ActionChoice Game::chooseAction(const Character &attacker) {
    std::cout << attacker.name << ", choose your action:" << std::endl;
    std::cout << "1. Attack" << std::endl;
    std::cout << "2. Heal" << std::endl;

    int choice = 0;

    while (choice < 1 || choice > 2) {
        std::cout << "Enter the number of your action choice (1-2): ";
        std::cin >> choice;
        if (choice < 1 || choice > 2) {
            std::cout << "Invalid choice. Please choose a number between 1 and 2." << std::endl;
        }
        else {
            if (choice == 1) {
                return chooseAttack(attacker, attack_list);
            } else {
                return chooseHeal(attacker, heal);
            }
        }
    }

    return ActionChoice(); // Return an empty action choice if no valid choice is made (should not happen)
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
            return p_attack_list[choice - 1]; // Return the chosen attack
        }
    }

    return Attack(); // Return an empty attack if no valid choice is made (should not happen)

}

Heal Game::chooseHeal(const Character &attacker, Heal p_heal) {
    std::cout << attacker.name << ", you have chosen to heal." << std::endl;
    std::cout << "Healing Amount: " << p_heal.healAmount << std::endl;
    return p_heal;
}

void Game::handlePlayerTurn(Character &attacker, Character &defender) {

    system("clear"); // Clear the console screen (works on Unix-like systems)

    if (!attacker.isAlive() || !defender.isAlive()) {
        std::cout << "Game Over!" << std::endl;
        return;
    }

    displayCharacterStats(attacker);
    displayCharacterStats(defender);

    std::cout << attacker.name << "'s turn. Choose an attack:" << std::endl;

    ActionChoice action = chooseAction(attacker);
    
    std::visit([&](const auto& selected) {
        using T = std::decay_t<decltype(selected)>;

        if constexpr (std::is_same_v<T, Heal>) {
            attacker.heal(selected.healAmount);
            std::cout << attacker.name << " healed for " << selected.healAmount << " health!" << std::endl;
        } else {
            attacker.attack(defender, selected);
        }
    }, action);

    return;

}

void Game::displayCharacterStats(const Character &character) {
    std::cout << character.name << " - Health: " << character.health << "\n";
    std::cout << character.sprite << "\n";
}
