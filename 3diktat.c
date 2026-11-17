#include <stdio.h>

int power(int basis, int exponent) {
    int e = 1;

    for (int i = 0; i < exponent; i++) {
        e = e*basis;
    }

    return e;
}

int main() {
    printf("Funktion Test: %d\n", power(2, 4) == 16);
    printf("Funktion Test: %d\n", power(3, 2) == 9);
    printf("Funktion Test: %d\n", power(1283764, 0) == 1);
    return 0;
}