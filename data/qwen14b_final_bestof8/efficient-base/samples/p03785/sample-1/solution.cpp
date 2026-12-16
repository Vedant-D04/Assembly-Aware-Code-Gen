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

    double buses = 0;
    int i = 0;
    while (i < N) {
        int start = T[i];
        int end = start + K;
        int count = 0;
        while (i < N && T[i] <= end) {
            ++count;
            if (count == C) {
                ++buses;
                count = 0;
                start = T[i];
                end = start + K;
            }
            ++i;
        }
        if (count > 0) {
            ++buses;
        }
    }

    cout << static_cast<long long>(buses) << '\n';

    return 0;
}
