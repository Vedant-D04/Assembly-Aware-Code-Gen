#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<long long, long long>> black_cells(N);
    for(auto &cell : black_cells) {
        cin >> cell.first >> cell.second;
    }
    
    // Initialize result array
    vector<long long> result(10, 0);
    
    // Sort black cells for easier processing
    sort(black_cells.begin(), black_cells.end());
    
    // Iterate over each black cell
    for(const auto &cell : black_cells) {
        long long r = cell.first;
        long long c = cell.second;
        
        // Calculate the number of 3x3 subrectangles this cell is part of
        long long top = max(1LL, r - 1);
        long long bottom = min(H, r + 1);
        long long left = max(1LL, c - 1);
        long long right = min(W, c + 1);
        
        long long num_subrectangles = (bottom - top + 1) * (right - left + 1);
        
        // Increment the count for the number of black cells in these subrectangles
        for(long long j = 1; j <= 9; ++j) {
            if(num_subrectangles >= j) {
                result[j] += num_subrectangles - j + 1;
            }
        }
    }
    
    // Subtract the counts for subrectangles with more than 9 black cells
    for(long long j = 10; j <= 9 * N; ++j) {
        result[9] -= max(0LL, j - 9);
    }
    
    // Print the results
    for(long long j = 0; j <= 9; ++j) {
        cout << result[j] << endl;
    }
    
    return 0;
}
