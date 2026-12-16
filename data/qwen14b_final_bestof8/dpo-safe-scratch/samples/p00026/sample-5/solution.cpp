#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Define the size of the paper
const int N = 10;

// Directions for the ink spreading
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

void spread_ink(vector<vector<int>>& paper, int x, int y, int size) {
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i] * size;
        int ny = y + dy[i] * size;
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            paper[nx][ny]++;
        }
    }
}

int main() {
    vector<vector<int>> paper(N, vector<int>(N, 0));
    
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        
        spread_ink(paper, x, y, size);
    }
    
    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (paper[i][j] == 0) {
                zero_count++;
            }
            max_density = max(max_density, paper[i][j]);
        }
    }
    
    cout << zero_count << endl;
    cout << max_density << endl;
    
    return 0;
}
