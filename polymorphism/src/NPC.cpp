#include "NPC.h"
#include <string>
using namespace std;

NPC::NPC(string name, int health, int weapon_strength, string weapon_type)
    : Object(name),
      Character(name, health),
      Weapon(name, weapon_strength, weapon_type)
{
    original_health = getHealth();
    in_rage = false;
}

string NPC::getCharacterInfo() const {
    return "NPC Name: " + getName()
         + ", NPC Type: " + getCharacterType()
         + ", Health: " + to_string(getHealth()) + ".";
}

string NPC::getWeaponInfo() const {
    int bonus = getWeaponStrength();
    return "Weapon Name: " + getName()
         + ", Weapon Type: " + getWeaponType()
         + ", Attack Bonus: " + to_string(bonus)
         + "\nThe player has an attack bonus of "
         + to_string(bonus) + ".";
}

string NPC::getCharacterType() const {
    string type = getWeaponType();
    if (type == "Sword") {
        return "NPC(Warrior)";
    }
    if (type == "Bow") {
        return "NPC(Archer)";
    }
    if (type == "Dagger") {
        return "NPC(Assassin)";
    }
    return "NPC";
}

string NPC::describe() const {
    string ragedUp;
    if (inRage()) {
        ragedUp = "Yes";
    } else {
        ragedUp = "No";
    }
    return "Type: " + getCharacterType()
         + ", Name: " + getName()
         + ", Health: " + to_string(getHealth())
         + ", Weapon: " + getWeaponType()
         + ", Attack Value: " + to_string(getAttackValue()) + ".\n"
         + "In Rage: " + ragedUp + ".";
}

bool NPC::inRage() const {
    if (!isAlive()) {
        return false;
    }
    return in_rage;
}

int NPC::getAttackValue() const {
    return getWeaponStrength();
}

void NPC::receiveDamage(int dmg) {
    if (!isAlive()) {
        return;
    }

    int damage_to_apply = dmg;

    if (in_rage) {
        damage_to_apply = dmg / 2;
    }

    Character::receiveDamage(damage_to_apply);

    if (!in_rage && isAlive() && getHealth() <= original_health / 2) {
        in_rage = true;
    }
}