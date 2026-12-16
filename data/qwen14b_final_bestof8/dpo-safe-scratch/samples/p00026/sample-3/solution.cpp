#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    string input;
    
    while (getline(cin, input)) {
        int x, y, s;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &s);
        
        // Apply the ink drop based on its size
        for (int i = max(0, x - s); i <= min(9, x + s); ++i) {
            for (int j = max(0, y - s); j <= min(9, y + s); ++j) {
                if ((i == x && j == y) || 
                    (s == 1 && (abs(i - x) + abs(j - y) == 1)) ||
                    (s == 2 && (abs(i - x) + abs(j - y) <= 2)) ||
                    (s == 3 && (abs(i - x) + abs(j - y) <= 3))) {
                    paper[i][j]++;
                }
            }
        }
    }
    
    int zero_count = 0;
    int max_density = 0;
    
    for (const auto& row : paper) {
        for (int cell : row) {
            if (cell == 0) {
                zero_count++;
            }
            if (cell > max_density) {
                max_density = cell;
            }
        }
    }
    
    cout << zero_count << endl;
    cout << max_density << endl;
    
    return 0;
}
