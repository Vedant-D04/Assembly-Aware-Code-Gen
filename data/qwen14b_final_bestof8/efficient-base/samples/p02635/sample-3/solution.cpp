#include <iostream>
#include <string>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    int zero_count = 0;
    for (char c : S) {
        if (c == '0') {
            zero_count++;
        }
    }

    long long result = 1;
    for (int i = 0; i < n; ++i) {
        if (S[i] == '0') {
            result = result * (zero_count - 1) % MOD;
            zero_count--;
        } else {
            result = result * zero_count % MOD;
        }
    }

    cout << result << '\n';
    return 0;
}
