#include <iostream>
#include <vector>
#include <numeric>

const int MOD = 1000000007;

long long factorial(int n) {
    if (n == 0 || n == 1)
        return 1;
    long long result = 1;
    for (int i = 2; i <= n; ++i)
        result = (result * i) % MOD;
    return result;
}

long long combination(long long n, long long k) {
    if (k > n - k)
        k = n - k;
    long long result = 1;
    for (int i = 1; i <= k; ++i)
        result = (result * (n - i + 1)) % MOD;
    result = (result * factorial(k)) % MOD;
    return result;
}

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i)
        cin >> difficulties[i];
    
    long long totalWays = 1;
    for (int i = 0; i < N; ++i) {
        long long waysToPlay = combination(i + 1, T);
        totalWays = (totalWays * waysToPlay) % MOD;
    }
    
    cout << totalWays << endl;
    
    return 0;
}
