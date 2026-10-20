#include <iostream>
#include <vector>
#include <stack>
using namespace std;

int largestRectangleArea(vector<int>& heights) {
    int n = heights.size();
    stack<int> s;
    int max_area = 0;
    for (int i = 0; i <= n; ++i) {
        while (!s.empty() && (i == n || heights[s.top()] >= heights[i])) {
            int height = heights[s.top()];
            s.pop();
            int width = s.empty() ? i : i - s.top() - 1;
            max_area = max(max_area, height * width);
        }
        s.push(i);
    }
    return max_area;
}

int largestRectangleInMatrix(vector<vector<int>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) return 0;
    int H = matrix.size(), W = matrix[0].size();
    vector<int> heights(W, 0);
    int max_area = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (matrix[i][j] == 0) {
                heights[j]++;
            } else {
                heights[j] = 0;
            }
        }
        max_area = max(max_area, largestRectangleArea(heights));
    }
    return max_area;
}

int main() {
    int H, W;
    cin >> H >> W;
    vector<vector<int>> matrix(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> matrix[i][j];
        }
    }
    cout << largestRectangleInMatrix(matrix) << endl;
    return 0;
}
