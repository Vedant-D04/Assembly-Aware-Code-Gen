#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> intervals(N);
    for (int i = 0; i < N; ++i) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    
    // Sort intervals by their lower bounds
    sort(intervals.begin(), intervals.end());
    
    set<int> possible_medians;
    
    if (N % 2 == 1) {
        // Odd number of elements, median is the middle element
        int mid = N / 2;
        for (int i = 0; i <= mid; ++i) {
            int lower_bound = max(intervals[i].first, intervals[mid].first);
            int upper_bound = min(intervals[i].second, intervals[mid].second);
            if (lower_bound <= upper_bound) {
                possible_medians.insert(lower_bound);
            }
        }
    } else {
        // Even number of elements, median is the average of the two middle elements
        int mid1 = N / 2 - 1;
        int mid2 = N / 2;
        
        for (int i = 0; i <= mid1; ++i) {
            for (int j = mid2; j < N; ++j) {
                int lower_bound = max(intervals[i].first, intervals[j].first);
                int upper_bound = min(intervals[i].second, intervals[j].second);
                if (lower_bound <= upper_bound) {
                    possible_medians.insert(lower_bound);
                    possible_medians.insert(upper_bound);
                }
            }
        }
    }
    
    cout << possible_medians.size() << endl;
    
    return 0;
}
