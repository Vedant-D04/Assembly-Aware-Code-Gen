#include <stack>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int largestRectangle(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<int> heights(n, 0);
    int maxArea = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == '1') {
                heights[j] += 1;
            } else {
                heights[j] = 0;
            }
        }

        vector<int> left(n), right(n);
        stack<int> s;

        for (int j = 0; j < n; ++j) {
            while (!s.empty() && heights[s.top()] >= heights[j]) {
                s.pop();
            }
            if (s.empty()) {
                left[j] = 0;
            } else {
                left[j] = s.top() + 1;
            }
            s.push(j);
        }

        while (!s.empty()) {
            s.pop();
        }

        for (int j = n - 1; j >= 0; --j) {
            while (!s.empty() && heights[s.top()] >= heights[j]) {
                s.pop();
            }
            if (s.empty()) {
                right[j] = n - 1;
            } else {
                right[j] = s.top() - 1;
            }
            s.push(j);
        }

        for (int j = 0; j < n; ++j) {
            maxArea = max(maxArea, heights[j] * (right[j] - left[j] + 1));
        }
    }

    return maxArea;
}

int main() {
    int m;
    cin >> m;
    cin.ignore();

    for (int i = 0; i < m; ++i) {
        vector<vector<int>> grid(5, vector<int>(5));
        for (int j = 0; j < 5; ++j) {
            for (int k = 0; k < 5; ++k) {
                char c;
                cin >> c;
                grid[j][k] = c - '0';
            }
        }
        cout << largestRectangle(grid) << endl;
        if (i < m - 1) {
            cin.ignore(); // Ignore the empty line between maps
        }
    }

    return 0;
}
