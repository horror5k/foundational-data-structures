# C-Style Singly Linked List Queue

A queue implemented over a singly linked list in C-style C++, demonstrated through a futsal team recruitment simulation.

## Overview

The queue follows strict FIFO ordering. A recruitment algorithm pulls batches of applicants, selects the best candidate from each batch by goal count, and returns the rest to the back of the queue — repeating until a full team of 5 is assembled.

## Data Structures

```
Player        — name and goal count
LLNode        — node wrapping a Player pointer with a next pointer
Queue         — head/tail pointers and size, wrapping LLNodes
```

## Interface

```cpp
// Queue operations
Queue *newQueue();
void queuePushPlayerEntry(Queue *q, Player *entry);
void queuePopPlayerEntry(Queue *q);
Player *queueFront(Queue *q);
Player *queueBack(Queue *q);
std::size_t queueSize(const Queue *q);
void printQueue(const Queue *q);
void deleteQueue(Queue *q);

// Recruitment
Player *teamBestOfBatch(Queue *q, int k);
void teamCreateFromBest(Queue *applicant_q, Queue *welcome_q, int batch_size);
```

## Recruitment Algorithm

Given a queue of applicants and a batch size `k`:
1. Dequeue `k` players
2. Select the one with the most goals
3. Return the remaining `k-1` to the back of the queue in original order
4. Repeat until 5 players are selected

## Complexity

| Operation | Time |
|---|---|
| queuePushPlayerEntry | O(1) |
| queuePopPlayerEntry | O(1) |
| queueFront / queueBack | O(1) |
| teamBestOfBatch | O(k) |
| teamCreateFromBest | O(n × k) |

## Memory

All nodes and players are heap-allocated. Every allocation has a corresponding deallocation — no leaks. Built and tested with AddressSanitizer (`-fsanitize=address`).

## Files

- `include/player.h` — `Player` struct
- `include/llqueue.h` — `LLNode` and `Queue` structs
- `include/futsal.h` — recruitment function declarations
- `src/player.cpp` — player allocation and printing
- `src/llqueue.cpp` — queue operations
- `src/futsal.cpp` — batch selection and team assembly

## Building

```bash
g++ -std=c++17 -fsanitize=address -I include src/player.cpp src/llqueue.cpp src/futsal.cpp src/main.cpp -o run
./run
```