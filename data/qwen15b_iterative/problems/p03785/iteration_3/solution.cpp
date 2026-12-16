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

    int count = 0;
    int current_time = 0;

    for (int t : T) {
        // If the current time plus K is less than or equal to the next arrival time,
        // we need another bus
        if (current_time + K <= t) {
            count++;
            current_time = t;
        } else {
            // Find the first bus that can carry the next passenger
            auto it = upper_bound(T.begin(), T.end(), current_time + K);
            if (it != T.end()) {
                current_time = *it;
                count++;
            }
        }
    }

    cout << count << endl;

    return 0;
}
