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

    long long total_time = 0;

    for (int i = 0; i < N; ++i) {
        if (i > 0) {
            total_time += x[i] - x[i - 1];
        }
        total_time += T;
    }

    total_time += E - x[N - 1];

    cout << total_time;

    return 0;
}
