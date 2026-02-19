#include "Weapon.h"
#include <string>
using namespace std;

static int clamp_weapon(int w) {
    if (w < 0) {
        return 0;
    }
    if (w > Weapon::max_weapon_strength) {
        return Weapon::max_weapon_strength;
    }
    return w;
}

Weapon::Weapon(string name, int weapon_strength, string weapon_type) : Object(name) {
    this->weapon_strength = clamp_weapon(weapon_strength);
    this->weapon_type = weapon_type;
}

string Weapon::getWeaponType() const {
    return weapon_type;
}

string Weapon::describe() const {
    return "Type: Weapon, Name: " + getName()
         + ", It is a " + weapon_type
         + " with a weapon strength of " + to_string(weapon_strength) + ".";
}

int Weapon::getWeaponStrength() const {
    return weapon_strength;
}