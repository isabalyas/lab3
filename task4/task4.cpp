#include "task4.h"
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void runTask4() {
    int n, m;
    cin >> n >> m;
    
    vector<int> a(n);
    for (int &x : a) cin >> x;
    
    vector<long long> dp(n + 1, 0);
    vector<long long> suffix_sum(n + 1, 0);
    
    for (int i = n - 1; i >= 0; --i) {
        suffix_sum[i] = suffix_sum[i + 1] + a[i];
    }
    
    for (int i = n - 1; i >= 0; --i) {
        long long max_score = -1e18;
        long long sum = 0;
        
        for (int k = 1; k <= m && i + k <= n; ++k) {
            sum += a[i + k - 1];
            long long player_score = sum + suffix_sum[i + k] - dp[i + k];
            max_score = max(max_score, player_score);
        }
        dp[i] = max_score;
    }
    
    if (dp[0] > suffix_sum[0] - dp[0])
        cout << "1\n";
    else
        cout << "0\n";
}