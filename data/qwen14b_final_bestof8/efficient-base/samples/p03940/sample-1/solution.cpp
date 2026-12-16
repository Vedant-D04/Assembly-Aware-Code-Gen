#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long E, T;
    cin >> N >> E >> T;

    vector<long long> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }

    long long total_time = 0;

    for (int i = 0; i < N; ++i) {
        // Move to the bear
        total_time += x[i];

        // Wait for the coin
        total_time += T;

        // Move to the next bear or the exit
        if (i + 1 < N) {
            total_time += x[i + 1] - x[i];
        } else {
            total_time += E - x[i];
        }
    }

    cout << total_time << '\n';

    return 0;
}
