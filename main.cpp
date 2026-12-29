#include "core/game.hpp"
#include "types/character.hpp"
#include "types/actions/attack.hpp"
#include "core/file_handler.hpp"

#include <iostream>
#include <string>
#include <fstream>
#include "third_party/json.hpp"

using namespace std;
using json = nlohmann::json;

int main(){

    json characterJson = FileHandler::loadJsonFromFile("data/players.json");

    auto player_1 = FileHandler::CreateCharacterFromJson(characterJson.at("player_1"));
    auto player_2 = FileHandler::CreateCharacterFromJson(characterJson.at("player_2"));

    Game game;
    game.startGame();

    while (game.isRunning) {
        game.handlePlayerTurn(player_1, player_2);

        if (!player_2.isAlive()) {
            std::cout << player_1.name << " wins!" << std::endl;
            break;
        }

        game.handlePlayerTurn(player_2, player_1);
        
        if (!player_1.isAlive()) {
            std::cout << player_2.name << " wins!" << std::endl;
            break;
        }
    }

    return 0;
}