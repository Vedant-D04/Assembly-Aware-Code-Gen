#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> intervals(2 * N);
    for (int i = 0; i < N; ++i) {
        cin >> intervals[2 * i].first >> intervals[2 * i + 1].second;
    }
    
    // Sort intervals based on start time
    sort(intervals.begin(), intervals.end());
    
    int max_wake_ups = 0;
    int current_time = 0;
    int wake_up_start = 14400; // 4:00 AM in seconds
    int wake_up_end = 25200;   // 7:00 AM in seconds
    
    for (const auto& interval : intervals) {
        int sleep_start = current_time;
        int sleep_end = sleep_start + interval.first;
        
        if (sleep_end > wake_up_start && sleep_start < wake_up_end) {
            // Calculate overlap with the wake-up period
            int overlap_start = max(sleep_start, wake_up_start);
            int overlap_end = min(sleep_end, wake_up_end);
            int overlap_duration = overlap_end - overlap_start;
            
            // Calculate the number of wake-ups during this overlap
            int wake_ups_in_overlap = overlap_duration / interval.second;
            max_wake_ups += wake_ups_in_overlap;
        }
        
        // Move to the next interval
        current_time = sleep_end + interval.second;
    }
    
    cout << max_wake_ups << endl;
    return 0;
}
