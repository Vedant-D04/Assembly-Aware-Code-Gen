#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 25;
int m, n, d;
vector<vector<int>> grid(MAXN, vector<int>(MAXN));
vector<vector<int>> toggled(MAXN, vector<int>(MAXN));

void toggle(int x, int y) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (abs(i - x) + abs(j - y) <= d) {
                toggled[i][j] ^= 1;
            }
        }
    }
}

bool canTurnOffAllLights() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] != toggled[i][j]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    while (cin >> m >> n >> d) {
        if (m == 0 && n == 0 && d == 0) break;
        
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                cin >> grid[i][j];
                toggled[i][j] = 0;
            }
        }
        
        bool result = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] != toggled[i][j]) {
                    toggle(i, j);
                    if (!canTurnOffAllLights()) {
                        result = false;
                        break;
                    }
                }
            }
            if (!result) break;
        }
        
        cout << (result ? "1" : "0") << endl;
    }
    return 0;
}
