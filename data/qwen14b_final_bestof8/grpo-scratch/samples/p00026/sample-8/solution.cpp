#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

void spreadInk(vector<vector<int>>& grid, int x, int y, int size) {
    int n = grid.size();
    for (int i = -size; i <= size; ++i) {
        for (int j = -size; j <= size; ++j) {
            int dx = x + i;
            int dy = y + j;
            if (dx >= 0 && dx < n && dy >= 0 && dy < n) {
                grid[dx][dy]++;
            }
        }
    }
}

int main() {
    vector<vector<int>> grid(10, vector<int>(10, 0));
    
    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        
        stringstream ss(line);
        int x, y, size;
        char comma;
        
        ss >> x >> comma >> y >> comma >> size;
        
        spreadInk(grid, x, y, size);
    }
    
    int zeroCount = 0;
    int maxDensity = 0;
    
    for (const auto& row : grid) {
        for (int cell : row) {
            if (cell == 0) {
                zeroCount++;
            }
            maxDensity = max(maxDensity, cell);
        }
    }
    
    cout << zeroCount << endl;
    cout << maxDensity << endl;
    
    return 0;
}
