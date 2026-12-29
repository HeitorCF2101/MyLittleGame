#include "types/actions/attack.hpp"

Attack::Attack(const std::string &actionName, int actionAccuracy, int actionDamage) : Action(actionName, actionAccuracy), damage(actionDamage) {
}