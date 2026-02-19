#include "llqueue.h"
#include "player.h"
#include "futsal.h"
#include <string>

int main() {
    Queue *q = newQueue();
    printPlayer(queueFront(q));
    queuePushPlayerEntry(q, newPlayer("A", 5));
    queuePushPlayerEntry(q, newPlayer("B", 10));
    queuePushPlayerEntry(q, newPlayer("C", 3));
    queuePushPlayerEntry(q, newPlayer("D", 4));
    queuePushPlayerEntry(q, newPlayer("E", 2));
    queuePushPlayerEntry(q, newPlayer("F", 7));
    queuePushPlayerEntry(q, newPlayer("G", 1));

    printQueue(q);

    Queue *welcome_q = newQueue();
    teamCreateFromBest(q, welcome_q, 3);
    
    // printQueue(welcome_q);

    deleteQueue(q);
    deleteQueue(welcome_q);
}