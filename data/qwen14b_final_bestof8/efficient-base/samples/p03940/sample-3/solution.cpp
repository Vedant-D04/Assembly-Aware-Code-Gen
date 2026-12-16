#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, E, T;
    cin >> N >> E >> T;

    long long last_position = 0;
    long long total_time = 0;

    for(long long i = 0; i < N; ++i) {
        long long x;
        cin >> x;
        // Move to the bear
        total_time += x - last_position;
        // Wait for the coin
        total_time += T;
        // Update last position
        last_position = x;
    }

    // Move to the exit
    total_time += E - last_position;

    cout << total_time << '\n';

    return 0;
}
