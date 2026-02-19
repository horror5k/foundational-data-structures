#include "Character.h"
#include <string>
using namespace std;

static int clamp_health(int h) {
    if (h < 0) {
        return 0;
    }
    if (h > Character::max_health) {
        return Character::max_health;
    }
    return h;
}

Character::Character(string name, int health) : Object(name) {
    this->health = clamp_health(health);
}

bool Character::isAlive() const {
    return health > 0;
}

string Character::getCharacterType() const {
    return "Character";
}

string Character::describe() const {
    return "Type: " + getCharacterType()
         + ", Name: " + getName()
         + ", Health: " + to_string(health) + ".";
}

int Character::getHealth() const {
    return health;
}

int Character::getAttackValue() const {
    return 0;
}

void Character::receiveDamage(int dmg) {
    health -= dmg;
    if (health < 0) {
        health = 0;
    }
}