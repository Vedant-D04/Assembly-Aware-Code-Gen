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

    // Sort the arrival times
    sort(T.begin(), T.end());

    int ans = 0;
    int current_time = 0;

    for (int t : T) {
        // If the current time plus K is less than the next arrival time,
        // we need another bus
        if (current_time + K < t) {
            ++ans;
            current_time = t;
        }
    }

    cout << ans << endl;

    return 0;
}
