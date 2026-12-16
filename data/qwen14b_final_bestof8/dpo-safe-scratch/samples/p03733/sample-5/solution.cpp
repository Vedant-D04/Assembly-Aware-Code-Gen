#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long t;
    cin >> n >> t;

    vector<long long> times(n);
    for (auto &time : times) {
        cin >> time;
    }

    long long total_time = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || times[i] >= times[i - 1] + t) {
            total_time += t;
        } else {
            total_time += times[i] + t - times[i - 1];
        }
    }

    cout << total_time;

    return 0;
}
