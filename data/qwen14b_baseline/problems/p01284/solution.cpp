#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int T;
    while (cin >> T && T != 0) {
        vector<int> cycle(T);
        for (int i = 0; i < T; ++i) {
            cin >> cycle[i];
        }
        
        int N;
        cin >> N;
        vector<pair<int, int>> interviews(N);
        for (int i = 0; i < N; ++i) {
            cin >> interviews[i].first >> interviews[i].second;
        }
        
        // Sort interviews by day
        sort(interviews.begin(), interviews.end());
        
        int caffeine_count = 0;
        int current_day = 1;
        int current_hour = 0;
        
        for (const auto& interview : interviews) {
            int interview_day = interview.first;
            int interview_hour = interview.second;
            
            // Calculate the number of days until the interview
            int days_until_interview = interview_day - current_day;
            
            // Calculate the total hours slept until the interview
            int total_hours_slept = 0;
            for (int i = 0; i < days_until_interview; ++i) {
                total_hours_slept += cycle[(current_day + i - 1) % T];
            }
            
            // Calculate the remaining hours needed to reach the interview hour
            int remaining_hours = interview_hour - (current_hour + total_hours_slept);
            
            if (remaining_hours <= 0) {
                // If Peter is already late or on time, he needs caffeine
                caffeine_count++;
                current_hour = 1; // Reset to 1 hour after taking caffeine
            } else {
                // Otherwise, add the remaining hours to the current hour
                current_hour += total_hours_slept + remaining_hours;
            }
            
            // Move to the next day
            current_day = interview_day;
        }
        
        cout << caffeine_count << endl;
    }
    
    return 0;
}
