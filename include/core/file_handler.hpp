#include "third_party/json.hpp"

#include "types/actions/attack.hpp"
#include "types/actions/heal.hpp"
#include "types/character.hpp"

#include <iostream>
#include <string>
#include <fstream>

using json = nlohmann::json;

class FileHandler {
    public:
        FileHandler() = default;
        ~FileHandler() = default;

        static json loadJsonFromFile(const std::string &filePath);

        static Character CreateCharacterFromJson(const json &characterJson);

        static Attack CreateAttackFromJson(const json &attackJson);
        static Heal CreateHealFromJson(const json &healJson);
};