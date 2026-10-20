#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N;
        cin >> N;
        if (cin.fail()) break; // End of input

        if (N == 0) {
            cout << "0\n";
            continue;
        }

        vector<int> times(N);
        for (int i = 0; i < N; ++i) {
            cin >> times[i];
        }

        sort(times.begin(), times.end());

        long long penalty = 0;
        for (int i = 0; i < N; ++i) {
            penalty += times[i] * (N - i);
        }

        cout << penalty << "\n";
    }

    return 0;
}
