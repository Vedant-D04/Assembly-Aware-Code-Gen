#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

int main() {
    vector<vector<int>> paper(10, vector<int>(10, 0));
    
    string input;
    while (getline(cin, input)) {
        stringstream ss(input);
        int x, y, size;
        char comma;
        
        ss >> x >> comma >> y >> comma >> size;
        
        // Define the impact area based on the size of the ink drop
        vector<pair<int, int>> offsets;
        if (size == 1) {
            offsets = {{0, 0}};
        } else if (size == 2) {
            offsets = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 0}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
        } else if (size == 3) {
            offsets = {{-2, -2}, {-2, -1}, {-2, 0}, {-2, 1}, {-2, 2},
                       {-1, -2}, {-1, -1}, {-1, 0}, {-1, 1}, {-1, 2},
                       {0, -2}, {0, -1}, {0, 0}, {0, 1}, {0, 2},
                       {1, -2}, {1, -1}, {1, 0}, {1, 1}, {1, 2},
                       {2, -2}, {2, -1}, {2, 0}, {2, 1}, {2, 2}};
        }
        
        for (const auto& offset : offsets) {
            int nx = x + offset.first;
            int ny = y + offset.second;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                paper[nx][ny]++;
            }
        }
    }
    
    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (paper[i][j] == 0) {
                zero_count++;
            }
            if (paper[i][j] > max_density) {
                max_density = paper[i][j];
            }
        }
    }
    
    cout << zero_count << endl;
    cout << max_density << endl;
    
    return 0;
}
