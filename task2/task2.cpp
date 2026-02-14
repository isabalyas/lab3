#include "task2.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <algorithm>
#include <iomanip>
#include <climits>
#include <tuple>
using namespace std;

static mt19937 mRand(random_device{}());

int randInt(int a, int b) {
    return uniform_int_distribution<int>(a, b)(mRand);
}

double randDouble(double a, double b) {
    return uniform_real_distribution<double>(a, b)(mRand);
}

vector<int> eratosfen(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i)
                isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= n; ++i)
        if (isPrime[i]) primes.push_back(i);
    return primes;
}

long powMod(long a, long b, int mod) {
    long res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

int calculateIterations(double errorProb) {
    int it = 0;
    double currProb = 1.0;
    while (currProb > errorProb) {
        currProb /= 4.0;
        ++it;
    }
    return it;
}

pair<int, vector<int> > generateMillerCandidate(const vector<int>& primes, int bits) {
    int maxInd = 0;
    while (maxInd < (int)primes.size() && primes[maxInd] < (1 << (bits - 1))) ++maxInd;
    if (maxInd == 0) maxInd = 1;
    
    int m = 1;
    vector<int> usedPrimes;
    int attempts = 0;
    
    while (attempts < 1000) {
        attempts++;
        int idx = randInt(0, maxInd - 1);
        int power = randInt(1, bits - 1);
        
        long tmp = 1;
        for (int i = 0; i < power; ++i) {
            if (tmp > INT32_MAX / primes[idx]) {
                tmp = INT32_MAX;
                break;
            }
            tmp *= primes[idx];
        }
        
        if (tmp > 0 && m <= INT32_MAX / tmp) {
            m *= tmp;
            usedPrimes.push_back(primes[idx]);
        }
        
        if (m > (1 << (bits - 2))) {
            if (m >= (1 << (bits - 1))) {
                m = 1;
                usedPrimes.clear();
            } else {
                int n = 2 * m + 1;
                if (n <= (1 << bits)) {
                    return make_pair(n, usedPrimes);
                } else {
                    m = 1;
                    usedPrimes.clear();
                }
            }
        }
    }
    return make_pair((1 << bits) - 1, vector<int>());
}

bool millerTest(int n, const vector<int>& q, int iterations) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    
    vector<int> aValues;
    int iter = min(iterations, n - 3);
    for (int i = 0; i < iter; ++i)
        aValues.push_back(randInt(2, n - 2));
    
    for (size_t i = 0; i < aValues.size(); ++i)
        if (powMod(aValues[i], n - 1, n) != 1) return false;
    
    for (size_t i = 0; i < q.size(); ++i) {
        if (q[i] == 0) continue;
        bool isPrime = false;
        for (size_t j = 0; j < aValues.size(); ++j) {
            if (powMod(aValues[j], (n - 1) / q[i], n) != 1) {
                isPrime = true;
                break;
            }
        }
        if (!isPrime) return false;
    }
    return true;
}

pair<int, vector<int> > generatePocklingtonCandidate(const vector<int>& primes, int bits) {
    if (bits == 8) {
        vector<int> primesUpTo256 = eratosfen(256);
        vector<int> smallPrimes;
        for (int p : primesUpTo256) {
            if (p > (1 << (bits - 1)) && p < (1 << bits)) {
                smallPrimes.push_back(p);
            }
        }
        int idx = randInt(0, smallPrimes.size() - 1);
        vector<int> dummy;
        dummy.push_back(smallPrimes[idx] / 2);
        return make_pair(smallPrimes[idx], dummy);
    }
    
    int halfBits = bits / 2;
    if (halfBits < 2) halfBits = 2;
    
    int maxInd = 0;
    while (maxInd < (int)primes.size() && primes[maxInd] < (1 << (halfBits + 1))) ++maxInd;
    if (maxInd == 0) maxInd = 1;
    
    int attempts = 0;
    while (attempts < 10000) {
        attempts++;
        
        int F = 1;
        vector<int> usedPrimes;
        
        for (int i = 0; i < 3; i++) {
            int idx = randInt(0, maxInd - 1);
            long long temp = (long long)F * primes[idx];
            if (temp <= INT32_MAX && temp < (1LL << (halfBits + 1))) {
                F *= primes[idx];
                usedPrimes.push_back(primes[idx]);
            }
        }
        
        if (F <= (1 << halfBits) || F >= (1 << (halfBits + 1))) {
            F = (1 << halfBits) + 1;
            usedPrimes.clear();
            usedPrimes.push_back(primes[randInt(0, maxInd - 1)]);
        }
        
        int minR = (1 << (halfBits - 1)) + 1;
        int maxR = (1 << halfBits) - 1;
        if (minR > maxR) minR = maxR;
        
        int R = randInt(minR, maxR);
        if (R % 2 != 0) R++;
        if (R > maxR) R = maxR;
        if (R % 2 != 0) R -= 2;
        if (R < minR) continue;
        
        long long n = (long long)R * F + 1;
        
        if (n <= (1 << bits) && n > (1 << (bits - 1)) && n % 2 != 0) {
            return make_pair((int)n, usedPrimes);
        }
    }
    
    int base = (1 << (bits - 1)) + 1;
    for (int i = 0; i < 100; i++) {
        int p = base + 2 * i;
        if (p <= (1 << bits) && p % 2 != 0) {
            return make_pair(p, vector<int>());
        }
    }
    return make_pair((1 << bits) - 1, vector<int>());
}

bool pocklingtonTest(int n, const vector<int>& F, int iterations) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    
    for (int i = 0; i < iterations; ++i) {
        int a = randInt(2, n - 2);
        if (powMod(a, n - 1, n) != 1) return false;
        
        bool passed = false;
        for (size_t j = 0; j < F.size(); ++j) {
            if (F[j] == 0) continue;
            if (powMod(a, (n - 1) / F[j], n) == 1) {
                passed = true;
                break;
            }
        }
        if (!passed) return true;
    }
    return false;
}

bool millerRabinTest(int n, int iterations) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    
    int d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        ++s;
    }
    
    for (int i = 0; i < iterations; ++i) {
        int a = randInt(2, n - 2);
        long x = powMod(a, d, n);
        
        if (x == 1 || x == n - 1) continue;
        
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = powMod(x, 2, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

int gostGenerate(const vector<int>& primes, int bits) {
    int halfBits = bits / 2;
    if (halfBits < 2) halfBits = 2;
    
    int maxInd = 0;
    while (maxInd < (int)primes.size() && primes[maxInd] < (1 << halfBits)) ++maxInd;
    if (maxInd == 0) maxInd = 1;
    
    int attempts = 0;
    while (attempts < 5000) {
        attempts++;
        int q = primes[randInt(0, maxInd - 1)];
        
        double xi = randDouble(0, 1);
        double n_val = pow(2, bits - 1) / q + (pow(2, bits - 1) * xi / q);
        int N = ceil(n_val);
        if (N % 2 != 0) ++N;
        
        for (int u = 0; u < 1000; u += 2) {
            long long p = (long long)(N + u) * q + 1;
            if (p > (1 << bits)) break;
            if (p < (1 << (bits - 1))) continue;
            if (p % 2 == 0) continue;
            
            if (powMod(2, p - 1, p) == 1 && powMod(2, N + u, p) != 1) {
                return (int)p;
            }
        }
    }
    vector<int> candidates;
    for (int p : primes) {
        if (p > (1 << (bits - 1)) && p < (1 << bits)) {
            candidates.push_back(p);
        }
    }
    if (!candidates.empty()) {
        return candidates[randInt(0, candidates.size() - 1)];
    }
    
    return (1 << bits) - 1;
}

void runTask2() {
    cout << unitbuf;
    cout << "========== ЗАДАНИЕ 2: ТЕСТЫ НА ПРОСТОТУ ==========\n\n";
    
    vector<int> primes = eratosfen(500);
    cout << "Таблица простых чисел до 500: " << primes.size() << " чисел\n";
    
    int bits;
    cout << "Введите размер чисел в битах (7-31): ";
    cin >> bits;
    if (bits < 7 || bits > 31) {
        cout << "Ошибка: некорректный размер!\n";
        return;
    }
    
    const double ERROR_PROB = 0.1;
    int testIterations = calculateIterations(ERROR_PROB);
    cout << "Итераций вероятностного теста: " << testIterations << " (ошибка <= " << ERROR_PROB << ")\n\n";
    
    vector<tuple<int, char, int, string> > allNumbers;
    int rejectCount = 0;
    
    cout << "--- Миллер ---\n";
    int millerCount = 0;
    while (millerCount < 10) {
        pair<int, vector<int> > res = generateMillerCandidate(primes, bits);
        int n = res.first;
        vector<int> q = res.second;
        
        if (n <= 1 || n > (1 << bits)) continue;
        
        bool duplicate = false;
        for (size_t i = 0; i < allNumbers.size(); ++i)
            if (get<0>(allNumbers[i]) == n) { duplicate = true; break; }
        if (duplicate) continue;
        
        bool isPrime = millerTest(n, q, 5);
        if (!isPrime) continue;
        
        bool probPrime = millerRabinTest(n, testIterations);
        char status = probPrime ? '+' : '-';
        allNumbers.push_back(make_tuple(n, status, rejectCount, "Миллер"));
        ++millerCount;
        if (!probPrime) ++rejectCount;
        cout << "  " << n << " (" << status << ")\n";
    }
    
    cout << "\n--- Поклингтон ---\n";
    int pockCount = 0;
    while (pockCount < 10) {
        pair<int, vector<int> > res = generatePocklingtonCandidate(primes, bits);
        int n = res.first;
        vector<int> F = res.second;
        
        if (n <= 1 || n > (1 << bits)) continue;
        if (n % 2 == 0) continue;
        
        bool duplicate = false;
        for (size_t i = 0; i < allNumbers.size(); ++i)
            if (get<0>(allNumbers[i]) == n) { duplicate = true; break; }
        if (duplicate) continue;
        
        bool isPrime = pocklingtonTest(n, F, 5);
        if (!isPrime) continue;
        
        bool probPrime = millerRabinTest(n, testIterations);
        char status = probPrime ? '+' : '-';
        allNumbers.push_back(make_tuple(n, status, rejectCount, "Поклингтон"));
        ++pockCount;
        if (!probPrime) ++rejectCount;
        cout << "  " << n << " (" << status << ")\n";
    }
    
    cout << "\n--- ГОСТ ---\n";
    int gostCount = 0;
    while (gostCount < 10) {
        int p = gostGenerate(primes, bits);
        
        if (p <= 1 || p > (1 << bits)) continue;
        if (p % 2 == 0) continue;
        
        bool probPrime = millerRabinTest(p, testIterations);
        char status = probPrime ? '+' : '-';
        allNumbers.push_back(make_tuple(p, status, rejectCount, "ГОСТ"));
        ++gostCount;
        if (!probPrime) ++rejectCount;
        cout << "  " << p << " (" << status << ")\n";
    }
    
    cout << "\n==================== РЕЗУЛЬТАТЫ ====================\n";
    cout << " №     Число    Статус   k   Метод     \n";
    cout << "----------------------------------------\n";
    for (size_t i = 0; i < allNumbers.size(); ++i) {
        cout << " " << setw(2) << i + 1 << "   " 
             << setw(9) << get<0>(allNumbers[i]) << "     "
             << get<1>(allNumbers[i]) << "      "
             << setw(2) << get<2>(allNumbers[i]) << "   "
             << get<3>(allNumbers[i]) << "\n";
    }
    cout << "\nk = " << rejectCount << "\n";
}