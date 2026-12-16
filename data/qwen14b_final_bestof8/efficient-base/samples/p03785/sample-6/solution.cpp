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
    for (int i = 0; i < N;) {
        double end_time = T[i] + K;
        int j = i;
        while (j < N && T[j] <= end_time) {
            ++j;
        }
        int passengers = j - i;
        buses += (passengers + C - 1) / C;
        i = j;
    }

    cout << static_cast<int>(buses) << '\n';

    return 0;
}
