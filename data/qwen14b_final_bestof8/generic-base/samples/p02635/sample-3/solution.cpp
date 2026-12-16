#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    vector<int> zeros(n + 1), ones(n + 1);

    // Count prefix sums of zeros and ones
    for (int i = 0; i < n; ++i) {
        zeros[i + 1] = zeros[i] + (S[i] == '0');
        ones[i + 1] = ones[i] + (S[i] == '1');
    }

    long long total = 1;
    for (int i = 0; i < n; ++i) {
        if (S[i] == '0') {
            int right_ones = ones[n] - ones[i + 1];
            int moves = min(K, right_ones);
            total = (total * (moves + 1)) % MOD;
        }
    }

    cout << total << endl;
    return 0;
}
