#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    
    vector<vector<string>> grid(H, vector<string>(W));
    
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }
    
    string target = "snuke";
    char rowLabel = 'A';
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] == target) {
                cout << char(rowLabel + i) << (j + 1);
                return 0;
            }
        }
        rowLabel++;
    }
    
    return 0;
}
