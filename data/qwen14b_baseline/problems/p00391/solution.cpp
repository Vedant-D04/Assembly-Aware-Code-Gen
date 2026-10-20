#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int W, H;
    cin >> W >> H;
    
    vector<int> a(W);
    for (int &x : a) cin >> x;
    
    vector<int> b(H);
    for (int &x : b) cin >> x;
    
    // Check if the sum of elements in a equals the sum of elements in b
    if (accumulate(a.begin(), a.end(), 0) != accumulate(b.begin(), b.end(), 0)) {
        cout << 0;
        return 0;
    }
    
    // Check if there exists a valid grid configuration
    vector<vector<int>> grid(H, vector<int>(W, 0));
    
    // Try to place treasures according to the first series
    for (int i = 0; i < W; ++i) {
        int count = a[i];
        for (int j = 0; j < H && count > 0; ++j) {
            if (grid[j][i] == 0) {
                grid[j][i] = 1;
                --count;
            }
        }
    }
    
    // Verify if the second series matches the grid configuration
    for (int j = 0; j < H; ++j) {
        int count = 0;
        for (int i = 0; i < W; ++i) {
            if (grid[j][i] == 1) {
                ++count;
            }
        }
        if (count != b[j]) {
            cout << 0;
            return 0;
        }
    }
    
    cout << 1;
    return 0;
}
