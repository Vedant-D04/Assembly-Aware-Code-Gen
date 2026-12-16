#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    long long R, C, N;
    cin >> R >> C >> N;
    
    // Arrays to store the values of the filled cells
    vector<vector<long long>> grid(R + 1, vector<long long>(C + 1, -1));
    
    // Map to store the values of the filled cells grouped by their parity
    unordered_map<int, unordered_map<int, long long>> groups[2][2];
    
    for (long long i = 0; i < N; ++i) {
        long long r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
        
        // Determine the parity group
        int rParity = (r % 2);
        int cParity = (c % 2);
        
        if (groups[rParity][cParity].find(r) == groups[rParity][cParity].end()) {
            groups[rParity][cParity][r] = a;
        } else {
            if (groups[rParity][cParity][r] != a) {
                cout << "No";
                return 0;
            }
        }
    }
    
    // Check consistency within each group
    for (int rParity = 0; rParity < 2; ++rParity) {
        for (int cParity = 0; cParity < 2; ++cParity) {
            auto& group = groups[rParity][cParity];
            for (auto& [r, value] : group) {
                if (r + 1 <= R && group.find(r + 1) != group.end()) {
                    if (group[r + 1] != value) {
                        cout << "No";
                        return 0;
                    }
                }
            }
        }
    }
    
    cout << "Yes";
    return 0;
}
