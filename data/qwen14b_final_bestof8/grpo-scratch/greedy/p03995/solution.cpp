#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<int>> grid(R + 1, vector<int>(C + 1, -1));
    unordered_map<int, unordered_map<int, int>> values;

    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
        values[r][c] = a;
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] == -1) {
                int sum1 = (values.count(r - 1) && values[r - 1].count(c - 1)) ? values[r - 1][c - 1] : 0;
                int sum2 = (values.count(r - 1) && values[r - 1].count(c + 1)) ? values[r - 1][c + 1] : 0;
                int sum3 = (values.count(r + 1) && values[r + 1].count(c - 1)) ? values[r + 1][c - 1] : 0;
                int sum4 = (values.count(r + 1) && values[r + 1].count(c + 1)) ? values[r + 1][c + 1] : 0;

                if (sum1 != -1 && sum3 != -1 && sum1 + sum3 != sum2 + sum4) {
                    cout << "No" << endl;
                    return 0;
                }

                if (sum2 != -1 && sum4 != -1 && sum1 + sum3 != sum2 + sum4) {
                    cout << "No" << endl;
                    return 0;
                }

                if (sum1 != -1 && sum2 != -1 && sum3 != -1) {
                    grid[r][c] = sum2 + sum3 - sum1;
                } else if (sum1 != -1 && sum3 != -1 && sum4 != -1) {
                    grid[r][c] = sum4 + sum1 - sum3;
                } else if (sum2 != -1 && sum3 != -1 && sum4 != -1) {
                    grid[r][c] = sum1 + sum4 - sum2;
                } else if (sum1 != -1 && sum2 != -1 && sum4 != -1) {
                    grid[r][c] = sum3 + sum2 - sum1;
                } else if (sum1 != -1 && sum2 != -1) {
                    grid[r][c] = sum2;
                } else if (sum1 != -1 && sum3 != -1) {
                    grid[r][c] = sum1;
                } else if (sum2 != -1 && sum4 != -1) {
                    grid[r][c] = sum4;
                } else if (sum3 != -1 && sum4 != -1) {
                    grid[r][c] = sum3;
                } else {
                    grid[r][c] = 0;
                }

                if (grid[r][c] < 0) {
                    cout << "No" << endl;
                    return 0;
                }
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
