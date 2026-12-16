#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

void spreadInk(vector<vector<int>>& grid, int x, int y, int size) {
    int n = grid.size();
    for(int i = max(0, x - size + 1); i <= min(n - 1, x + size - 1); ++i) {
        for(int j = max(0, y - size + 1); j <= min(n - 1, y + size - 1); ++j) {
            grid[i][j]++;
        }
    }
}

int main() {
    vector<vector<int>> grid(10, vector<int>(10, 0));
    string input;
    while(getline(cin, input)) {
        stringstream ss(input);
        int x, y, s;
        char c;
        ss >> x >> c >> y >> c >> s;
        spreadInk(grid, x, y, s);
    }

    int zeroCount = 0;
    int maxDensity = 0;
    for(int i = 0; i < 10; ++i) {
        for(int j = 0; j < 10; ++j) {
            if(grid[i][j] == 0) zeroCount++;
            maxDensity = max(maxDensity, grid[i][j]);
        }
    }

    cout << zeroCount << endl;
    cout << maxDensity << endl;

    return 0;
}
