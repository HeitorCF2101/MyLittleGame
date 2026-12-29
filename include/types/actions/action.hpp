#pragma once

#include <string>

class Action{
    public:
        std::string name;
        int accuracy;

        Action(const std::string &actionName, int actionAccuracy);
        Action() = default;

        ~Action() = default;
};