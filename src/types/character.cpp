#include "types/character.hpp"

Character::Character(const std::string &characterName, const std::string &characterSprite, int characterHealth)
    : name(characterName), sprite(characterSprite), health(characterHealth) {
}

const bool Character::isAlive() {
    return health > 0;
}

void Character::renderCharacter() {
    std::cout << "Character: " << name << std::endl;
    std::cout << "Sprite: " << sprite << std::endl;
    std::cout << "Health: " << health << std::endl;
}

void Character::attack(Character &target, const Attack &attack) {
    std::cout << name << " attacks " << target.name << " with " << attack.name << "!" << std::endl;
    target.takeDamage(attack.damage);
}

void Character::takeDamage(int damage) {
    health -= damage;
    if (health < 0) {
        health = 0;
    }
    std::cout << name << " takes " << damage << " damage! Remaining health: " << health << std::endl;
}

void Character::heal(int amount) {
    health += amount;
    std::cout << name << " heals for " << amount << " health! Current health: " << health << std::endl;
}