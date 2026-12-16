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

    vector<long long> bears(N);
    for (int i = 0; i < N; ++i) {
        cin >> bears[i];
    }

    long long time = 0;
    for (int i = 0; i < N; ++i) {
        // Move to the bear's position
        time += abs(bears[i] - (i == 0 ? 0 : bears[i - 1]));
        // Wait for the coin
        time += T;
    }
    // Move to the exit
    time += E - bears.back();

    cout << time << '\n';

    return 0;
}
