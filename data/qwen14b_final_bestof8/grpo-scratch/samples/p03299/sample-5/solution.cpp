#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

// Function to calculate (base^exp) % mod
long long power(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

// Function to calculate the number of ways to paint the grid
long long count_ways(const vector<int>& heights) {
    int N = heights.size();
    vector<long long> dp(N + 1, 1);
    
    for (int i = 1; i < N; ++i) {
        int diff = min(heights[i], heights[i - 1]) - 1;
        dp[i + 1] = dp[i] * power(4, diff) % MOD;
    }
    
    return dp[N];
}

int main() {
    int N;
    cin >> N;
    vector<int> heights(N);
    for (int& h : heights) cin >> h;
    
    cout << count_ways(heights) << endl;
    
    return 0;
}
