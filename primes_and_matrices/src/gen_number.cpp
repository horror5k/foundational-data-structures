#include "../include/gen_number.h"
#include <cmath>

using namespace std;

int generateNum() {
    int r = rand();
    return (10 + (r % 90));
}

int doubleNum(int num) {
    return (num * 2);
}

int reverseDigit(int num) {
    int reversed = 0;
    while (num > 0) {
        int digit = num % 10;
        reversed = reversed * 10 + digit;
        num /= 10;
    }
    return reversed;
}

int sumDigits(int num) {
    int sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

int raisePow2_3_4(int num, int exp) {
    return (pow(num, exp));
}

int raiseFirstDigitPowSecondDigit(int num) {
    int base = (num / 10);
    int exp = (num % 10);
    return pow(base, exp);
}

int raiseFirstAndSecondDigitPowThirdDigit(int num) {
    int base = (num / 10);
    int exp  = (num % 10);
    return pow(base, exp);
}