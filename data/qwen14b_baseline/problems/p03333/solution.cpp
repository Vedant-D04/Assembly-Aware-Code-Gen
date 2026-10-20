#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> segments(N);
    for (int i = 0; i < N; ++i) {
        cin >> segments[i].first >> segments[i].second;
    }
    
    // Sort segments by their left endpoint
    sort(segments.begin(), segments.end());
    
    int current_position = 0;
    long long total_distance = 0;
    
    for (const auto& segment : segments) {
        int L = segment.first;
        int R = segment.second;
        
        // Calculate the distance Takahashi needs to travel to reach the farthest point in the segment
        if (current_position <= L) {
            total_distance += R - L;
            current_position = R;
        } else if (current_position >= R) {
            total_distance += current_position - L;
            current_position = L;
        } else {
            // If current position is inside the segment, stay at the current position
            total_distance += 0;
        }
    }
    
    // Return to the origin
    total_distance += abs(current_position);
    
    cout << total_distance << endl;
    
    return 0;
}
