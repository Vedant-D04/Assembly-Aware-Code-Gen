#include <iostream>
#include <vector>
#include <unordered_map>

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

    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            int a = grid[r][c];
            int b = grid[r][c + 1];
            int d = grid[r + 1][c];
            int e = grid[r + 1][c + 1];

            if (a == -1 && b == -1 && d == -1 && e == -1) {
                continue;
            } else if (a == -1 && b != -1 && d != -1 && e != -1) {
                a = e - d + b;
            } else if (a != -1 && b == -1 && d != -1 && e != -1) {
                b = e - d + a;
            } else if (a != -1 && b != -1 && d == -1 && e != -1) {
                d = e - b + a;
            } else if (a != -1 && b != -1 && d != -1 && e == -1) {
                e = d + b - a;
            } else if (a == -1 && b == -1 && d != -1 && e != -1) {
                a = e - d;
            } else if (a == -1 && b != -1 && d == -1 && e != -1) {
                d = e - b;
            } else if (a != -1 && b == -1 && d == -1 && e != -1) {
                b = e - a;
            } else if (a != -1 && b != -1 && d == -1 && e == -1) {
                d = b - a;
            } else if (a == -1 && b != -1 && d != -1 && e == -1) {
                a = b - d;
            } else if (a != -1 && b == -1 && d != -1 && e == -1) {
                b = a + d - e;
            } else if (a != -1 && b != -1 && d == -1 && e == -1) {
                d = a + e - b;
            } else if (a == -1 && b == -1 && d == -1 && e != -1) {
                a = e;
            } else if (a == -1 && b != -1 && d == -1 && e == -1) {
                a = b;
            } else if (a != -1 && b == -1 && d == -1 && e == -1) {
                b = a;
            } else if (a != -1 && b != -1 && d == -1 && e == -1) {
                d = a;
            } else if (a == -1 && b == -1 && d != -1 && e == -1) {
                a = d;
            } else if (a != -1 && b == -1 && d != -1 && e == -1) {
                b = d;
            } else if (a != -1 && b != -1 && d == -1 && e == -1) {
                d = b;
            }

            if (a + e != b + d) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
