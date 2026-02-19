// include the header file here
#include "../include/player.h"
#include <string>
#include <iostream>
using namespace std;


Player *newPlayer(std::string name, int num_goals) {
    Player* p = new Player{name, num_goals};
    return p;
}

Player *copyPlayer(const Player *p) {
    if (!p) {
        return nullptr;
    }
    return new Player{p->name, p->num_goals};
}

void printPlayer(const Player *p) {
    if (!p) {
        cout << "No player found!\n";
        return;
    }
    cout << "Player name: " << p->name << '\n';
    cout << "Total goals: " << p->num_goals << '\n';
}

void deletePlayer(Player *p) {
    delete p;
}