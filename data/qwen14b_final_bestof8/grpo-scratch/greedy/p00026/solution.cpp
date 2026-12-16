#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    
    // Define the impact areas for each size of ink drop
    vector<pair<int, int>> smallImpact = {{0, 0}};
    vector<pair<int, int>> mediumImpact = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 0}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    vector<pair<int, int>> largeImpact = {{-2, -2}, {-2, -1}, {-2, 0}, {-2, 1}, {-2, 2},
                                          {-1, -2}, {-1, -1}, {-1, 0}, {-1, 1}, {-1, 2},
                                          {0, -2}, {0, -1}, {0, 0}, {0, 1}, {0, 2},
                                          {1, -2}, {1, -1}, {1, 0}, {1, 1}, {1, 2},
                                          {2, -2}, {2, -1}, {2, 0}, {2, 1}, {2, 2}};
    
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        
        const vector<pair<int, int>>& impactArea = (size == 1) ? smallImpact : 
                                                  (size == 2) ? mediumImpact : largeImpact;
        
        for (const auto& [dx, dy] : impactArea) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                paper[nx][ny]++;
            }
        }
    }
    
    int zeroCount = 0;
    int maxDensity = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (paper[i][j] == 0) {
                zeroCount++;
            }
            maxDensity = max(maxDensity, paper[i][j]);
        }
    }
    
    cout << zeroCount << endl;
    cout << maxDensity << endl;
    
    return 0;
}
