#include "GameEngine.h"
#include "NPC.h"
#include "Player.h"

#include <iostream>

int main(){
    Player hero{"Herakles", 50, 25, "Club"};
    NPC enemy{"Hydra", 75, 30, "Bite"};
    GameEngine game(&hero, &enemy);
    game.run(std::cout);
    return 0;
}