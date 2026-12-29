#pragma once

#include "types/actions/action.hpp"

#include <iostream>
#include <string>

class Attack : public Action {
    public:
        int damage;

        Attack(const std::string &actionName, int actionAccuracy, int actionDamage);
        Attack() = default;

        ~Attack() = default;
};