#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Directions: Left, Right, Up, Down
    int dr[] = {0, 0, -1, 1};
    int dc[] = {-1, 1, 0, 0};

    // Map characters to indices
    unordered_map<char, int> dir_map = {{'L', 0}, {'R', 1}, {'U', 2}, {'D', 3}};

    bool out_of_bounds = false;

    for (long long i = 0; i < N && !out_of_bounds; ++i) {
        // Takahashi's turn
        int t_dir = dir_map[S[i]];
        int new_sr = sr + dr[t_dir];
        int new_sc = sc + dc[t_dir];
        if (new_sr < 1 || new_sr > H || new_sc < 1 || new_sc > W) {
            out_of_bounds = true;
            break;
        }
        sr = new_sr;
        sc = new_sc;

        // Aoki's turn
        int a_dir = dir_map[T[i]];
        new_sr = sr + dr[a_dir];
        new_sc = sc + dc[a_dir];
        if (new_sr < 1 || new_sr > H || new_sc < 1 || new_sc > W) {
            out_of_bounds = true;
            break;
        }
        sr = new_sr;
        sc = new_sc;
    }

    if (out_of_bounds) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }

    return 0;
}
