#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    long long R, C, N;
    cin >> R >> C >> N;
    
    vector<vector<pair<long long, long long>>> grid(R + 1, vector<pair<long long, long long>>(C + 1, {0, 0}));
    
    for(long long i = 0; i < N; ++i) {
        long long r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = {a, 1};
    }
    
    bool possible = true;
    
    for(long long r = 1; r <= R - 1; ++r) {
        for(long long c = 1; c <= C - 1; ++c) {
            long long a = grid[r][c].first;
            long long b = grid[r][c+1].first;
            long long d = grid[r+1][c].first;
            long long e = grid[r+1][c+1].first;
            
            if(grid[r][c].second == 0 && grid[r][c+1].second == 0 && grid[r+1][c].second == 0 && grid[r+1][c+1].second == 0) {
                // All values are unknown
                continue;
            } else if(grid[r][c].second == 0 && grid[r][c+1].second == 0 && grid[r+1][c].second == 0) {
                // Only e is known
                grid[r][c] = {e - d - b, 1};
            } else if(grid[r][c].second == 0 && grid[r][c+1].second == 0 && grid[r+1][c+1].second == 0) {
                // Only d is known
                grid[r][c] = {b + e - d, 1};
            } else if(grid[r][c].second == 0 && grid[r+1][c].second == 0 && grid[r+1][c+1].second == 0) {
                // Only b is known
                grid[r][c] = {d + e - b, 1};
            } else if(grid[r][c+1].second == 0 && grid[r+1][c].second == 0 && grid[r+1][c+1].second == 0) {
                // Only a is known
                grid[r][c+1] = {a + d - e, 1};
            } else if(grid[r][c].second == 0 && grid[r][c+1].second == 0) {
                // d and e are known
                if(d + e != a + b) {
                    possible = false;
                    break;
                }
                grid[r][c] = {d + e - b, 1};
            } else if(grid[r][c].second == 0 && grid[r+1][c].second == 0) {
                // b and e are known
                if(b + e != a + d) {
                    possible = false;
                    break;
                }
                grid[r][c] = {b + e - d, 1};
            } else if(grid[r][c].second == 0 && grid[r+1][c+1].second == 0) {
                // a and d are known
                if(a + d != b + e) {
                    possible = false;
                    break;
                }
                grid[r][c] = {a + d - b, 1};
            } else if(grid[r][c+1].second == 0 && grid[r+1][c].second == 0) {
                // a and b are known
                if(a + b != d + e) {
                    possible = false;
                    break;
                }
                grid[r][c+1] = {a + b - d, 1};
            } else if(grid[r][c+1].second == 0 && grid[r+1][c+1].second == 0) {
                // a and d are known
                if(a + d != b + e) {
                    possible = false;
                    break;
                }
                grid[r][c+1] = {a + d - b, 1};
            } else if(grid[r+1][c].second == 0 && grid[r+1][c+1].second == 0) {
                // b and e are known
                if(b + e != a + d) {
                    possible = false;
                    break;
                }
                grid[r+1][c] = {b + e - a, 1};
            } else if(grid[r][c].second == 0) {
                // a, b, d, and e are known
                if(a + d != b + e) {
                    possible = false;
                    break;
                }
                grid[r][c] = {a + d - b, 1};
            } else if(grid[r][c+1].second == 0) {
                // a, b, d, and e are known
                if(a + b != d + e) {
                    possible = false;
                    break;
                }
                grid[r][c+1] = {a + b - d, 1};
            } else if(grid[r+1][c].second == 0) {
                // a, b, d, and e are known
                if(a + b != d + e) {
                    possible = false;
                    break;
                }
                grid[r+1][c] = {a + b - e, 1};
            } else if(grid[r+1][c+1].second == 0) {
                // a, b, d, and e are known
                if(a + d != b + e) {
                    possible = false;
                    break;
                }
                grid[r+1][c+1] = {a + d - b, 1};
            }
        }
        if(!possible) break;
    }
    
    if(possible) {
        for(long long r = 1; r <= R; ++r) {
            for(long long c = 1; c <= C; ++c) {
                if(grid[r][c].first < 0) {
                    possible = false;
                    break;
                }
            }
            if(!possible) break;
        }
    }
    
    if(possible) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
