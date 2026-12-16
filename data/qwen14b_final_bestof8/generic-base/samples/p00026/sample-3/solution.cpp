#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int grid[10][10] = {0};
    
    string input;
    while (getline(cin, input)) {
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        
        for (int i = max(0, x - size); i <= min(9, x + size); ++i) {
            for (int j = max(0, y - size); j <= min(9, y + size); ++j) {
                grid[i][j]++;
            }
        }
    }
    
    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) zero_count++;
            max_density = max(max_density, grid[i][j]);
        }
    }
    
    cout << zero_count << endl;
    cout << max_density << endl;
    
    return 0;
}
