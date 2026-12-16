#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    long long T;
    cin >> N >> T;
    
    vector<long long> times(N);
    for(auto &x: times) cin >> x;
    
    long long total_time = 0;
    for(int i = 0; i < N; ++i) {
        if(i == 0) {
            total_time += T;
        } else {
            if(times[i] >= times[i-1] + T) {
                total_time += T;
            } else {
                total_time += times[i] - times[i-1];
            }
        }
    }
    
    cout << total_time;
}
