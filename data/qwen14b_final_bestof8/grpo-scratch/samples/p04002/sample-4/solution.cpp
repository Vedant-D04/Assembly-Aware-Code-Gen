#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<long long, long long>> black_cells(N);
    for (int i = 0; i < N; ++i) {
        cin >> black_cells[i].first >> black_cells[i].second;
    }
    
    // Sort black cells for easier counting
    sort(black_cells.begin(), black_cells.end());
    
    // Initialize the result array
    vector<long long> result(10, 0);
    
    // Iterate over all possible top-left corners of 3x3 subrectangles
    for (long long i = 1; i <= H - 2; ++i) {
        for (long long j = 1; j <= W - 2; ++j) {
            int black_count = 0;
            
            // Check the 9 cells in the 3x3 subrectangle
            for (int di = 0; di < 3; ++di) {
                for (int dj = 0; dj < 3; ++dj) {
                    long long ai = i + di;
                    long long bj = j + dj;
                    
                    // Binary search to find if (ai, bj) is a black cell
                    auto it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(ai, bj));
                    if (it != black_cells.end() && it->first == ai && it->second == bj) {
                        ++black_count;
                    }
                }
            }
            
            // Increment the count for this black_count
            ++result[black_count];
        }
    }
    
    // Output the results
    for (int j = 0; j < 10; ++j) {
        cout << result[j] << "\n";
    }
    
    return 0;
}
