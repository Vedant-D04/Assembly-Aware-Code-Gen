#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<vector<int>> heights(n, vector<int>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> heights[i][j];
            }
        }

        vector<int> row_min(n, INT_MAX);
        vector<int> col_max(n, INT_MIN);

        // Find the shortest student in each row
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                row_min[i] = min(row_min[i], heights[i][j]);
            }
        }

        // Find the tallest student in each column
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < n; ++i) {
                col_max[j] = max(col_max[j], heights[i][j]);
            }
        }

        int result = 0;
        // Check if there is any student whose both hands are up
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (heights[i][j] == row_min[i] && heights[i][j] == col_max[j]) {
                    result = heights[i][j];
                    break;
                }
            }
            if (result != 0) break;
        }

        cout << result << endl;
    }
    return 0;
}
