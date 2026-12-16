#include <iostream>
using namespace std;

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
    if (k > n)
        return 0;
    return (factorial(n) / (factorial(k) * factorial(n - k))) % MOD;
}

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i)
        cin >> difficulties[i];
    
    long long totalWays = 0;
    for (int i = 0; i <= T; ++i) {
        long long ways = combination(N, i);
        totalWays = (totalWays + ways) % MOD;
    }
    
    cout << totalWays << endl;
    
    return 0;
}
