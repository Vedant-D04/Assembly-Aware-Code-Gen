#include <iostream>
#include <vector>
using namespace std;

void spread_ink(vector<vector<int>>& grid, int x, int y, int size) {
    int offsets[3][3][2] = {
        {{0,0}},
        {{-1,0},{1,0},{0,-1},{0,1}},
        {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}
    };
    for(auto offset : offsets[size-1]) {
        int nx = x + offset[0];
        int ny = y + offset[1];
        if(nx >= 0 && nx < 10 && ny >= 0 && ny < 10)
            grid[nx][ny]++;
    }
}

int main() {
    vector<vector<int>> grid(10, vector<int>(10, 0));
    string line;
    while(getline(cin, line)) {
        int x, y, s;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &s);
        spread_ink(grid, x, y, s);
    }
    int zero_cells = 0, max_density = 0;
    for(int i = 0; i < 10; i++) {
        for(int j = 0; j < 10; j++) {
            if(grid[i][j] == 0)
                zero_cells++;
            if(grid[i][j] > max_density)
                max_density = grid[i][j];
        }
    }
    cout << zero_cells << endl;
    cout << max_density << endl;
    return 0;
}
