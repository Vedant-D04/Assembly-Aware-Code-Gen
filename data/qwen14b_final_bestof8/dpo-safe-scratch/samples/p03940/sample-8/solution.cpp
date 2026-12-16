#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    vector<int> x(N);
    for (int &xi : x) cin >> xi;

    long long ans = 0;
    int last_pos = 0;
    for (int i = 0; i < N; ++i) {
        int wait_time = max(0, T - (x[i] - last_pos));
        ans += wait_time + (x[i] - last_pos);
        last_pos = x[i];
    }
    ans += E - last_pos;
    cout << ans;
}
