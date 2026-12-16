#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

// Function to calculate n choose k modulo MOD
long long binomial(int n, int k) {
    if (k > n) return 0;
    if (k == 0 || k == n) return 1;
    if (k > n - k) k = n - k; // Take advantage of symmetry
    long long res = 1;
    for (int i = 0; i < k; ++i) {
        res = res * (n - i) % MOD;
        res = res * inv(i + 1) % MOD;
    }
    return res;
}

// Precompute modular inverses using Fermat's little theorem
vector<long long> invs;
void precompute_invs(int max_val) {
    invs.resize(max_val + 1);
    invs[1] = 1;
    for (int i = 2; i <= max_val; ++i) {
        invs[i] = MOD - MOD / i * invs[MOD % i] % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    precompute_invs(100); // Precompute inverses up to 100

    long long result = 1;
    for (int i = 0; i < N - 1; ++i) {
        int overlap = min(h[i], h[i + 1]) - 1;
        if (overlap < 0) overlap = 0;
        overlap /= 2; // Each 2x2 subgrid contributes one factor of 2
        long long ways = binomial(2 * overlap, overlap);
        result = result * ways % MOD;
    }

    cout << result << '\n';
    return 0;
}
