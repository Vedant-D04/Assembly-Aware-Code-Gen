#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (long long &s : S) {
        cin >> s;
    }

    long long ans = 0;

    // Iterate over all possible split points
    for (long long i = 0; i <= N; ++i) {
        bool valid = true;
        for (long long j = 0; j < N; ++j) {
            if (j < i) {
                // Check condition for set X
                if (i > 0 && S[j] + A > S[i - 1]) {
                    valid = false;
                    break;
                }
                for (long long k = 0; k < j; ++k) {
                    if (abs(S[k] - S[j]) < A) {
                        valid = false;
                        break;
                    }
                }
            } else {
                // Check condition for set Y
                if (i < N && S[j] - B < S[i]) {
                    valid = false;
                    break;
                }
                for (long long k = i; k < j; ++k) {
                    if (abs(S[k] - S[j]) < B) {
                        valid = false;
                        break;
                    }
                }
            }
        }
        if (valid) {
            ans = (ans + 1) % MOD;
        }
    }

    cout << ans << endl;

    return 0;
}
