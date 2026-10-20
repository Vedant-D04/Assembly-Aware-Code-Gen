#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        
        // Apply the ink drop based on its size
        switch (size) {
            case 1: // Small
                if (x >= 0 && x < 10 && y >= 0 && y < 10) {
                    paper[x][y]++;
                }
                break;
            case 2: // Medium
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                            paper[nx][ny]++;
                        }
                    }
                }
                break;
            case 3: // Large
                for (int dx = -2; dx <= 2; ++dx) {
                    for (int dy = -2; dy <= 2; ++dy) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                            paper[nx][ny]++;
                        }
                    }
                }
                break;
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
