#include "types/actions/heal.hpp"

Heal::Heal(const std::string &actionName, int actionAccuracy, int healAmount) : Action(actionName, actionAccuracy), healAmount(healAmount) {
}