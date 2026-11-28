#include "library.h"


int prime_count(int a, int b) {
    if (a < 2)
        a = 2;
    int cnt = 0;
    for (int i = a; i <= b; i++) {
        int is_prime = 1;
        for (int j = 2; j < i; j++)
            if (!(i % j)) {
                is_prime = 0;
                break;
            }
        if (is_prime) 
            cnt++;
    }
    return cnt;
}


float e(int x) {
    if (x <= 0) return 1.0f;
    float res = 1.0f;
    float base = 1.0f + 1.0f / (float)x;
    for (int i = 0; i < x; i++)
        res *= base;
    return res;
}

