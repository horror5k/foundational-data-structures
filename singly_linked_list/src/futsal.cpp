#include "../include/llqueue.h"
#include "../include/player.h"
#include "../include/futsal.h"


Player* findBestInBatch(Queue* q, Queue* tmp_q, int batch_size) {
    if (!q || !tmp_q || batch_size <= 0 || queueSize(q) == 0) {
        return nullptr;
    }

    Player* best = nullptr;
    bool have_best = false;
    int best_goals = 0;

    for (int i = 0; i < batch_size && queueSize(q) > 0; ++i) {
        Player* cur = queueFront(q);

        if (cur) {
            if (!have_best || cur->num_goals > best_goals) {
                if (have_best) {
                    queuePushPlayerEntry(tmp_q, best);
                }
                best = copyPlayer(cur);
                best_goals = cur->num_goals;
                have_best = true;
            } else {
                queuePushPlayerEntry(tmp_q, copyPlayer(cur));
            }
        }

        queuePopPlayerEntry(q);
    }

    return best;
}

Player* teamBestOfBatch(Queue* q, int k) {
    if (!q || k <= 0 || queueSize(q) == 0) {
        return nullptr;
    }

    Queue* tmp_q = newQueue();
    Player* best = findBestInBatch(q, tmp_q, k);

    while (queueSize(tmp_q) > 0) {
        Player* p = queueFront(tmp_q);
        if (p) {
            queuePushPlayerEntry(q, copyPlayer(p));
        }
        queuePopPlayerEntry(tmp_q);
    }

    deleteQueue(tmp_q);
    return best;
}

void teamCreateFromBest(Queue* applicant_q, Queue* welcome_q, int batch_size) {
    if (!applicant_q || !welcome_q || batch_size <= 0) {
        return;
    }

    const int TEAM_SIZE = 5;
    while (queueSize(welcome_q) < TEAM_SIZE && queueSize(applicant_q) > 0) {
        Player* pick = teamBestOfBatch(applicant_q, batch_size);
        if (pick) {
            queuePushPlayerEntry(welcome_q, pick);
        }
    }
}