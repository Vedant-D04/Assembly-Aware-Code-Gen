#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> times(N);
    for (int i = 0; i < N; ++i) {
        cin >> times[i];
    }
    
    // Sort the times array
    sort(times.begin(), times.end());
    
    int total_time = 0;
    int current_time = 0;
    
    for (int time : times) {
        if (time > current_time + T) {
            // If the current time plus T is less than the next time,
            // the shower will emit water for T seconds starting from the next time.
            total_time += T;
            current_time = time;
        } else {
            // Otherwise, the shower will emit water for the remaining time until the next time.
            total_time += time - current_time;
            current_time = time;
        }
    }
    
    cout << total_time << endl;
    
    return 0;
}
