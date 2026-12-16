#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// Function to compute factorial modulo MOD
long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result = (result * i) % MOD;
    }
    return result;
}

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    if (S[0] == 'W' || S[2 * N - 1] == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> B(2 * N);
    B[0] = 1;
    for (int i = 1; i < 2 * N; ++i) {
        if (S[i - 1] == S[i]) {
            B[i] = B[i - 1] * (-1);
        } else {
            B[i] = B[i - 1];
        }
    }

    long long count = 1;
    long long ans = 1;
    for (int i = 1; i < 2 * N; ++i) {
        if (B[i] == 1) {
            count++;
        } else {
            ans = (ans * count) % MOD;
            count--;
        }
    }

    if (count != 0) {
        cout << 0 << '\n';
        return 0;
    }

    ans = (ans * factorial(N)) % MOD;
    cout << ans << '\n';
    return 0;
}
