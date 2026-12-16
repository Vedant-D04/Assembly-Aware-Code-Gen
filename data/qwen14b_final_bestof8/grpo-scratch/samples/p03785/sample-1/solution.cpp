#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;

    vector<int> T(N);
    for(int i = 0; i < N; ++i) {
        cin >> T[i];
    }

    sort(T.begin(), T.end());

    double buses = 0;
    for(int i = 0; i < N; i += C) {
        buses += 1.0;
        int end_time = T[min(i + C - 1, N - 1)] + K;
        while(i < N && T[i] <= end_time) {
            ++i;
        }
        --i;
    }

    cout << static_cast<int>(buses) << endl;

    return 0;
}
