#include <cstdio>
#include <vector>

using namespace std;

int read() {
    int f, c, x;
    while (!isdigit(c = getchar()) && c != '-'); 
    c == '-' ? (f = 1, x = 0) : (f = 0, x = c - '0');
    while (isdigit(c = getchar())) x = (x << 3) + (x << 1) + c - '0';
    return f ? -x : x;
}

int main() {
    int h = read(), w = read(), n = read();
    vector<long long> ans(11);
    
    // Precompute the total number of 3x3 subrectangles
    long long total_subrectangles = 1LL * (h - 2) * (w - 2);
    ans[0] = total_subrectangles;

    // Initialize a vector to track the counts of black cells in each 3x3 subrectangle
    vector<vector<int>> grid(h + 3, vector<int>(w + 3));

    for (int i = 0; i < n; ++i) {
        int x = read(), y = read();
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                int X = x + j, Y = y + k;
                if (X >= 3 && X <= h && Y >= 3 && Y <= w) {
                    ans[grid[X][Y]]--;
                    ans[++grid[X][Y]]++;
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) printf("%lld\n", ans[i]);
    return 0;
}
