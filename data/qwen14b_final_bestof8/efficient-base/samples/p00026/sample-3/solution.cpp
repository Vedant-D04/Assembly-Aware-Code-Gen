#include <iostream>
#include <sstream>
using namespace std;

const int SIZE = 10;
int grid[SIZE][SIZE] = {0};

void apply_ink(int x, int y, int size) {
    for (int i = x - size; i <= x + size; ++i) {
        for (int j = y - size; j <= y + size; ++j) {
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE) {
                ++grid[i][j];
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        stringstream ss(line);
        int x, y, size;
        char comma;
        ss >> x >> comma >> y >> comma >> size;
        apply_ink(x, y, size - 1); // size is 1-based, but we need 0-based index
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] == 0) {
                ++zero_count;
            }
            if (grid[i][j] > max_density) {
                max_density = grid[i][j];
            }
        }
    }

    cout << zero_count << '\n';
    cout << max_density << '\n';

    return 0;
}
