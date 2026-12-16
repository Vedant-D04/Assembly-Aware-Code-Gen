#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, T;
    cin >> N >> T;

    vector<int> times(N);
    for (int i = 0; i < N; ++i) {
        cin >> times[i];
    }

    sort(times.begin(), times.end());

    int current_time = 0;
    int total_time = 0;

    for (int time : times) {
        if (time > current_time) {
            total_time += time - current_time;
            current_time = time;
        } else {
            total_time += T;
        }
    }

    cout << total_time << endl;

    return 0;
}
