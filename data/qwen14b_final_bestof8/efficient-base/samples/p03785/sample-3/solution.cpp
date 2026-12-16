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
    int i = 0;
    while (i < N) {
        int start_time = T[i];
        int end_time = start_time + K;
        int count = 0;

        while (i < N && T[i] <= end_time) {
            ++count;
            if (count == C) {
                ++buses;
                count = 0;
                start_time = T[i];
                end_time = start_time + K;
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
