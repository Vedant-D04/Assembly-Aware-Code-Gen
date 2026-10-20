#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> p(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> p[i];
    }
    
    vector<pair<int, int>> swaps(M);
    for (int i = 0; i < M; ++i) {
        cin >> swaps[i].first >> swaps[i].second;
    }
    
    // Count the number of elements already in their correct position
    int fixed_count = 0;
    for (int i = 1; i <= N; ++i) {
        if (p[i] == i) {
            ++fixed_count;
        }
    }
    
    // Create a map to store the positions of each element
    unordered_map<int, vector<int>> pos_map;
    for (int i = 1; i <= N; ++i) {
        pos_map[p[i]].push_back(i);
    }
    
    // Try to fix more elements using the swaps
    for (const auto& [x, y] : swaps) {
        if (p[x] == x && p[y] != y) {
            // Swap p[x] and p[y]
            int temp = p[x];
            p[x] = p[y];
            p[y] = temp;
            
            // Update the positions in the map
            pos_map[p[x]].push_back(x);
            pos_map[p[y]].push_back(y);
            pos_map[p[x]].erase(remove(pos_map[p[x]].begin(), pos_map[p[x]].end(), y), pos_map[p[x]].end());
            pos_map[p[y]].erase(remove(pos_map[p[y]].begin(), pos_map[p[y]].end(), x), pos_map[p[y]].end());
            
            // Check if p[y] is now in its correct position
            if (p[y] == y) {
                ++fixed_count;
            }
        } else if (p[y] == y && p[x] != x) {
            // Swap p[x] and p[y]
            int temp = p[x];
            p[x] = p[y];
            p[y] = temp;
            
            // Update the positions in the map
            pos_map[p[x]].push_back(x);
            pos_map[p[y]].push_back(y);
            pos_map[p[x]].erase(remove(pos_map[p[x]].begin(), pos_map[p[x]].end(), y), pos_map[p[x]].end());
            pos_map[p[y]].erase(remove(pos_map[p[y]].begin(), pos_map[p[y]].end(), x), pos_map[p[y]].end());
            
            // Check if p[x] is now in its correct position
            if (p[x] == x) {
                ++fixed_count;
            }
        }
    }
    
    cout << fixed_count << endl;
    
    return 0;
}
