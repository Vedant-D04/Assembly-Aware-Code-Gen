#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, C, K;
    cin >> N >> C >> K;

    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }

    sort(T.begin(), T.end());

    int buses = 0;
    for (int i = 0; i < N;) {
        int start = T[i];
        int end = start + K;
        int count = 0;

        while (i < N && T[i] <= end) {
            ++count;
            if (count == C) {
                ++buses;
                count = 0;
            }
            ++i;
        }

        if (count > 0) {
            ++buses;
        }
    }

    cout << buses << '\n';

    return 0;
}
