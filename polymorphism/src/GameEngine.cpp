#include "GameEngine.h"
#include "Character.h"
#include "Player.h"
#include "NPC.h"
#include <ostream>
using namespace std;

GameEngine::GameEngine(Player* attacker, NPC* target)
    : turn_count(1),
      current(attacker),
      target(target),
      player(attacker),
      npc(target)
{}

void GameEngine::printState(ostream & output) const {
    output << "=====\n";
    output << "Turn: " << turn_count << "\n";

    if (current != nullptr) {
        output << "Current Character: " << current->getName() << "\n";
    } else {
        output << "Current Character: None\n";
    }

    if (player != nullptr) {
        output << "Player: " << player->describe() << "\n";
    } else {
        output << "Player: None\n";
    }

    if (npc != nullptr) {
        output << "NPC: " << npc->describe() << "\n";
    } else {
        output << "NPC: None\n";
    }

    output << "=====\n";
}

void GameEngine::logAction(ostream & output, const string& ch_type, int attack) {
    output << ch_type << " attacks for " << attack << " damage.\n";
}

void GameEngine::turnAction(ostream & output, Character *attacker, Character *target) {
    if (attacker == nullptr || target == nullptr) {
        return;
    }

    int attack_value = attacker->getAttackValue();
    target->receiveDamage(attack_value);
    logAction(output, attacker->getCharacterType(), attack_value);
}

void GameEngine::run(ostream & output) {
    if (current == nullptr || target == nullptr || player == nullptr || npc == nullptr) {
        return;
    }

    while (player->isAlive() && npc->isAlive()) {
        printState(output);
        turnAction(output, current, target);

        Character* temp = current;
        current = target;
        target = temp;

        turn_count += 1;
    }

    if (player->isAlive() && !npc->isAlive()) {
        output << "Player wins!\n";
    } else if (!player->isAlive() && npc->isAlive()) {
        output << "NPC wins!\n";
    }
}