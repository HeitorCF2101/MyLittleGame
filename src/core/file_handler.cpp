#include "core/file_handler.hpp"

using json = nlohmann::json;

json FileHandler::loadJsonFromFile(const std::string &filePath) {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filePath);
    }

    json jsonData;

    try {
        file >> jsonData;
    } catch (const json::parse_error &e) {
        throw std::runtime_error("Error parsing JSON from file: " + filePath + ". Error: " + std::string(e.what()));
    }

    if(file.is_open()) {
        file.close();
    }

    return jsonData;
}

Character FileHandler::CreateCharacterFromJson(const json &characterJson) {
    Character character;

    character.name = characterJson.at("name").get<std::string>();
    character.sprite = characterJson.at("sprite").get<std::string>();
    character.health = characterJson.at("health").get<int>();

    return character;
}

Attack FileHandler::CreateAttackFromJson(const json &attackJson) {
    Attack attack;

    attack.name = attackJson.at("name").get<std::string>();
    attack.damage = attackJson.at("damage").get<int>();
    attack.accuracy = attackJson.at("accuracy").get<int>();

    return attack;
}

Heal FileHandler::CreateHealFromJson(const json &healJson) {
    Heal heal;

    heal.name = healJson.at("name").get<std::string>();
    heal.healAmount = healJson.at("healAmount").get<int>();
    heal.accuracy = healJson.at("accuracy").get<int>();

    return heal;
}
