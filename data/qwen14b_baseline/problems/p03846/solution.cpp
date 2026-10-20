#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int &a : A) cin >> a;

    // Check if the reports are consistent
    vector<int> left(N), right(N);
    for (int i = 0; i < N; ++i) {
        if (A[i] > i || A[i] > N - i - 1) {
            cout << 0 << endl;
            return 0;
        }
        left[i] = i - A[i];
        right[i] = N - i - 1 - A[i];
    }

    // Count the number of valid permutations
    vector<int> count(N + 1, 0);
    count[0] = 1;
    for (int i = 0; i < N; ++i) {
        vector<int> new_count(N + 1, 0);
        for (int j = 0; j <= N; ++j) {
            if (count[j] == 0) continue;
            if (left[i] >= 0 && j + left[i] <= N) {
                new_count[j + left[i]] = (new_count[j + left[i]] + count[j]) % MOD;
            }
            if (right[i] >= 0 && j + right[i] <= N) {
                new_count[j + right[i]] = (new_count[j + right[i]] + count[j]) % MOD;
            }
        }
        count = new_count;
    }

    cout << count[N] << endl;
    return 0;
}
