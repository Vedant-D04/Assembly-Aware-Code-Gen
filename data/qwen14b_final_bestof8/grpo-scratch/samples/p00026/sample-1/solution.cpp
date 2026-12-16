#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Directions for each size of ink drop
vector<pair<int, int>> directions[4] = {
    {}, // No direction for size 0
    {{0, 0}}, // Small
    {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}, // Medium
    {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}} // Large
};

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        int x, y, s;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &s);
        
        for (const auto& dir : directions[s]) {
            int nx = x + dir.first;
            int ny = y + dir.second;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                paper[nx][ny]++;
            }
        }
    }
    
    int zero_cells = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (paper[i][j] == 0) {
                zero_cells++;
            }
            max_density = max(max_density, paper[i][j]);
        }
    }
    
    cout << zero_cells << endl;
    cout << max_density << endl;
    
    return 0;
}
