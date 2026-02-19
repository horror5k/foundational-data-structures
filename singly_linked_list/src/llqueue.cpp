#include "../include/llqueue.h"
#include "../include/player.h"
#include <iostream>

using namespace std;



LLNode *newLLNode(Player *p) {
    return new LLNode{nullptr, p};
}


void deleteLLNode(LLNode *lln) {
    if (!lln) {
        return;
    }
    
    deletePlayer(lln->entry);
    delete lln;   
}


Queue *newQueue() {
    return new Queue{0, nullptr, nullptr};
}


void queuePushPlayerEntry(Queue *q, Player *entry) {
    if (!q) {
        return;
    }
    LLNode* n = newLLNode(entry);
    
    if (q->tail) {
        q->tail->next = n;
        q->tail = n;
    } else {
        q->head = q->tail = n;
    }
    
    ++q->size;
}


void queuePopPlayerEntry(Queue *q) {
    if (!q || !q->head) {
        return;
    }
    
    LLNode* first = q->head;
    q->head = first->next;
    
    if (!q->head) {
       q->tail = nullptr; 
    }
    
    deleteLLNode(first);
    --q->size;
}


Player *queueFront(Queue *q) {
    if (!q || !q->head) {
        return nullptr;
    }
    
    return q->head->entry;
}


Player *queueBack(Queue *q) {
    if (!q || !q->tail) {
        return nullptr;
    }
    
    return q->tail->entry;
}


size_t queueSize(const Queue *q) {
    return q ? q->size : 0;
}


void printQueue(const Queue *q) {
    if (!q) {
        return;
    }
    
    const LLNode* cur = q->head;
    while (cur) {
        printPlayer(cur->entry);
        cur = cur->next;
    }
}


void deleteQueue(Queue *q) {
    if (!q) {
        return;
    }
    
    while (q->head) {
        queuePopPlayerEntry(q);
    }
    
    delete q;   
}
