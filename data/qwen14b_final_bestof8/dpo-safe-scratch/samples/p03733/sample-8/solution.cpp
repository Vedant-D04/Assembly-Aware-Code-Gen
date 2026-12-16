#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long T;
    cin >> N >> T;

    vector<long long> t(N);
    for (int i = 0; i < N; ++i) {
        cin >> t[i];
    }

    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0 || t[i] >= t[i - 1] + T) {
            total_time += T;
        } else {
            total_time += t[i] - t[i - 1];
        }
    }

    cout << total_time;
}
