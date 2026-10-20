#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void printZigzagMatrix(int N) {
    vector<vector<int>> matrix(N, vector<int>(N, 0));
    int num = 1;
    bool direction = true; // true for left to right, false for right to left

    for (int i = 0; i < N; ++i) {
        if (direction) {
            for (int j = 0; j < N; ++j) {
                matrix[i][j] = num++;
            }
        } else {
            for (int j = N - 1; j >= 0; --j) {
                matrix[i][j] = num++;
            }
        }
        direction = !direction;
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << setw(3) << matrix[i][j];
        }
        cout << endl;
    }
}

int main() {
    int testCase = 0;
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;
        cout << "Case " << ++testCase << ":" << endl;
        printZigzagMatrix(N);
    }
    return 0;
}
