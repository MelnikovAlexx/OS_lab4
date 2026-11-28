#include "library.h"
#include <stdlib.h>

const int MAX_SIZE = 500000;

int prime_count(int a, int b) {
    if (b < 2) 
        return 0;
    if (a < 2)
        a = 2;
    if (b > MAX_SIZE)
        b = MAX_SIZE;

    char sieve[b + 1];
    for (int i = 0; i <= b; i++)
        sieve[i] = 0;
            
    for (int i = 2; i * i <= b; i++) {
        if (!sieve[i]) {
            for (int j = i * i; j <= b; j += i)
                sieve[j] = 1;
        }
    }
    int cnt = 0;
    for (int i = a; i <= b; i++)
        cnt += (1 - sieve[i]);
    return cnt;
}

float e(int x) {
    if (x < 0) 
        return 0.0f;
    float res = 1.0f;
    float fact = 1.0f;
    for (int i = 1; i <= x; i++) {
        fact *= i;
        res += 1.0f / fact;
    }
    return res;
}
