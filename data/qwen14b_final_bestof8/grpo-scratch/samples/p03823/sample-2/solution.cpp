#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for (long long &s : S) {
        cin >> s;
    }

    long long count = 0;
    for (int i = 0; i <= N; ++i) {
        bool valid = true;
        for (int j = 0; j < i; ++j) {
            if (S[j] + A > S[i]) {
                valid = false;
                break;
            }
        }
        for (int j = i + 1; j < N; ++j) {
            if (S[j] - B < S[i]) {
                valid = false;
                break;
            }
        }
        if (valid) {
            count = (count + 1) % MOD;
        }
    }

    cout << count << endl;
    return 0;
}
