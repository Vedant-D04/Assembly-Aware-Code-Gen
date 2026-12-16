#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vl;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, C, K;
    cin >> N >> C >> K;

    vi T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }

    sort(T.begin(), T.end());

    int buses = 0;
    int current_bus_capacity = C;
    int last_departure_time = 0;

    for (int i = 0; i < N; ++i) {
        if (current_bus_capacity == 0 || T[i] > last_departure_time + K) {
            buses++;
            current_bus_capacity = C - 1;
            last_departure_time = T[i];
        } else {
            current_bus_capacity--;
        }
    }

    cout << buses << '\n';

    return 0;
}
