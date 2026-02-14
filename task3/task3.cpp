#include "task3.h"
#include <iostream>
#include <vector>
#include <cstdint>
using namespace std;

uint64_t gcd(uint64_t x, uint64_t y) {
    while (y != 0) {
        uint64_t temp = y;
        y = x % y;
        x = temp;
    }
    return x;
}

void runTask3() {
    int a, b;
    cout << "Введите a и b (1-10): ";
    cin >> a >> b;
    
    if (a < 1 || a > 10 || b < 1 || b > 10) {
        cout << "Ошибка: значения вне интервала 1-10" << endl;
        return;
    }
    
    if (b == 1) {
        cout << "infinity" << endl;
        return;
    }
    
    vector<vector<uint64_t>> S2(11, vector<uint64_t>(11, 0));
    S2[0][0] = 1;
    for (int n = 1; n <= 10; n++) {
        for (int k = 1; k <= n; k++) {
            S2[n][k] = k * S2[n-1][k] + S2[n-1][k-1];
        }
    }
    
    vector<uint64_t> fact(11, 1);
    for (int i = 1; i <= 10; i++) {
        fact[i] = fact[i-1] * i;
    }
    
    uint64_t denom = 1;
    for (int i = 0; i < a + 1; i++) {
        denom *= (b - 1);
    }
    
    uint64_t numer = 0;
    for (int k = 1; k <= a; k++) {
        uint64_t power = 1;
        for (int i = 0; i < a - k; i++) power *= (b - 1);
        numer += S2[a][k] * fact[k] * power;
    }
    numer *= b;
    
    uint64_t g = gcd(numer, denom);
    numer /= g;
    denom /= g;
    
    cout << "Сумма ряда: " << numer << '/' << denom << endl;
}