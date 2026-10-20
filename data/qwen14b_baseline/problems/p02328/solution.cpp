#include <iostream>
#include <vector>
#include <stack>

using namespace std;

long long largestRectangleArea(vector<int>& heights) {
    stack<int> s;
    long long max_area = 0;
    int n = heights.size();

    for (int i = 0; i <= n; ++i) {
        while (!s.empty() && (i == n || heights[s.top()] >= heights[i])) {
            int height = heights[s.top()];
            s.pop();
            int width = s.empty() ? i : i - s.top() - 1;
            max_area = max(max_area, (long long)height * width);
        }
        s.push(i);
    }

    return max_area;
}

int main() {
    int N;
    cin >> N;
    vector<int> heights(N);
    for (int i = 0; i < N; ++i) {
        cin >> heights[i];
    }

    cout << largestRectangleArea(heights) << endl;

    return 0;
}
