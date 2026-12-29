#pragma once

#include "types/actions/action.hpp"

class Heal : public Action {
    public:
        int healAmount;

        Heal(const std::string &actionName, int actionAccuracy, int healAmount);
        Heal() = default;

        ~Heal() = default;
};