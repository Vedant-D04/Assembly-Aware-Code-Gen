#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, C, K;
    cin >> N >> C >> K;
    vi T(N);
    for (auto &t : T) cin >> t;
    
    stable_sort(begin(T), end(T));
    
    int buses = 0;
    int i = 0;
    while (i < N) {
        int start_time = T[i];
        int available_spots = C;
        while (i < N && T[i] <= start_time + K && available_spots > 0) {
            ++i;
            --available_spots;
        }
        ++buses;
    }
    
    cout << buses << '\n';
    return 0;
}
