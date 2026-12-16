#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

void apply_ink(vector<vector<int>>& paper, int x, int y, int size) {
    // Define the shapes of ink spreading based on size
    vector<pair<int, int>> shapes[4] = {
        {}, // No spread for size 0
        {{0,0}}, // Small ink
        {{0,0}, {-1,0}, {1,0}, {0,-1}, {0,1}}, // Medium ink
        {{0,0}, {-1,0}, {1,0}, {0,-1}, {0,1}, {-1,-1}, {-1,1}, {1,-1}, {1,1}} // Large ink
    };

    for (const auto& [dx, dy] : shapes[size]) {
        int nx = x + dx;
        int ny = y + dy;
        if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
            paper[nx][ny]++;
        }
    }
}

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    string line;
    
    while (getline(cin, line)) {
        stringstream ss(line);
        int x, y, size;
        char comma;
        ss >> x >> comma >> y >> comma >> size;
        apply_ink(paper, x, y, size);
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
