#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<pair<int, int>> requests(M);
    for (int i = 0; i < M; ++i) {
        cin >> requests[i].first >> requests[i].second;
    }
    
    // Sort requests by the starting island
    sort(requests.begin(), requests.end());
    
    int removed_bridges = 0;
    int current_end = 1;
    
    for (const auto& request : requests) {
        int start = request.first;
        int end = request.second;
        
        if (start > current_end) {
            // If the start of the current request is beyond the current end,
            // we need to remove bridges to isolate the segment [current_end, start-1]
            removed_bridges += (start - current_end);
            current_end = end;
        } else if (end > current_end) {
            // If the end of the current request is beyond the current end,
            // extend the current end to cover this request
            current_end = end;
        }
    }
    
    cout << removed_bridges << endl;
    
    return 0;
}
