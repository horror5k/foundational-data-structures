#include "Player.h"
#include <string>
using namespace std;

int Player::health_multiplier(const string& weapon_type) {
    if (weapon_type == "Sword") {
        return 3;
    }
    if (weapon_type == "Bow") {
        return 2;
    }
    if (weapon_type == "Dagger") {
        return 1;
    }
    return 1;
}

int Player::attack_multiplier(const string& weapon_type) {
    if (weapon_type == "Sword") {
        return 1;
    }
    if (weapon_type == "Bow") {
        return 2;
    }
    if (weapon_type == "Dagger") {
        return 3;
    }
    return 1;
}


Player::Player(string name, int health, int weapon_strength, string weapon_type)
    : Object(name),
      Character(name, health * health_multiplier(weapon_type)),
      Weapon(name, weapon_strength, weapon_type) {
        
      }


string Player::getCharacterInfo() const {
    return "Name: " + getName()
         + ", Character Type: " + getCharacterType()
         + ", Health: " + to_string(getHealth()) + ".";
}

string Player::getWeaponInfo() const {
    int bonus = getWeaponStrength();
    int mult  = attack_multiplier(getWeaponType());
    return "Name: " + getName()
         + ", Weapon Type: " + getWeaponType()
         + ", Weapon Strength: " + to_string(bonus)
         + "\nThe player has an attack multiplier of "
         + to_string(mult) + ".";
}

string Player::getCharacterType() const {
    string type = getWeaponType();
    if (type == "Sword") {
        return "Player(Warrior)";
    }
    if (type == "Bow") {
        return "Player(Archer)";
    }
    if (type == "Dagger") {
        return "Player(Assassin)";
    }
    return "Player";
}

string Player::describe() const {
    return "Type: " + getCharacterType()
         + ", Name: " + getName()
         + ", Health: " + to_string(getHealth())
         + ", Weapon: " + getWeaponType()
         + ", Attack Value: " + to_string(getAttackValue()) + ".";
}

int Player::getAttackValue() const {
    int base  = getWeaponStrength();
    int mult  = attack_multiplier(getWeaponType());
    int value = base * mult;

    if (value < 0) {
        value = 0;
    }
    if (value > Weapon::max_weapon_strength) {
        value = Weapon::max_weapon_strength;
    }
    return value;
}

void Player::receiveDamage(int dmg) {
    Character::receiveDamage(dmg);
}