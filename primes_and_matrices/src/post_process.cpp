#include "../include/post_process.h"

using namespace std;

bool isNumPrime(int num) {
    if (num <= 1) return false;

    int i = 2;
    while (i * i <= num) {
        if (num % i == 0)
            return false;
        i = i + 1;
    }
    return true;
}

int addTen(int num) {
    return (num + 10);
}