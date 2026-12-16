#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    long long T;
    cin >> N >> T;
    
    vector<long long> times(N);
    for(auto &time: times){
        cin >> time;
    }
    
    long long total_time = 0;
    long long current_start = times[0];
    for(int i = 1; i < N; ++i){
        if(times[i] < current_start + T){
            // Overlapping interval
            total_time += times[i] - current_start;
            current_start = times[i];
        } else {
            // Non-overlapping interval
            total_time += T;
            current_start = times[i];
        }
    }
    // Add the last interval
    total_time += T;
    
    cout << total_time << endl;
    
    return 0;
}
