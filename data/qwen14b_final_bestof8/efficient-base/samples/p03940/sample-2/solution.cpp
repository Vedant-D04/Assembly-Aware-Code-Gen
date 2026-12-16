#include <iostream>
#include <vector>
#include <algorithm>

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

    // Calculate the time to reach each bear and give a candy
    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        // Time to reach the i-th bear
        long long reach_time = x[i];
        // Time to wait for the coin
        long long wait_time = T;
        // Total time for this bear
        total_time += reach_time + wait_time;
    }

    // Time to reach the exit after collecting all coins
    total_time += E - x[N-1];

    cout << total_time << '\n';

    return 0;
}
