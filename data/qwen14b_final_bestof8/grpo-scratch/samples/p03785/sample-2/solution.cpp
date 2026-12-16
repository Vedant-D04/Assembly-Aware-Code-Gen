#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;

    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }

    sort(T.begin(), T.end());

    double buses = 0;
    for (int i = 0; i < N; ) {
        int start = T[i];
        int count = 0;
        while (i < N && T[i] <= start + K) {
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

    cout << static_cast<int>(buses) << endl;
    return 0;
}
