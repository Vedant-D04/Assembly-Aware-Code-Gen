#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> black_cells(N);
    for (int i = 0; i < N; ++i) {
        cin >> black_cells[i].first >> black_cells[i].second;
    }

    vector<int> result(10, 0);

    // Calculate the number of 3x3 subrectangles containing exactly j black cells
    for (int j = 0; j <= 9; ++j) {
        result[j] = (H - 2) * (W - 2);
    }

    // Subtract the number of 3x3 subrectangles containing more than 9 black cells
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            for (int k = j + 1; k < N; ++k) {
                ll dx1 = abs(black_cells[i].first - black_cells[j].first);
                ll dy1 = abs(black_cells[i].second - black_cells[j].second);
                ll dx2 = abs(black_cells[i].first - black_cells[k].first);
                ll dy2 = abs(black_cells[i].second - black_cells[k].second);
                ll dx3 = abs(black_cells[j].first - black_cells[k].first);
                ll dy3 = abs(black_cells[j].second - black_cells[k].second);

                if (dx1 + dy1 <= 2 && dx2 + dy2 <= 2 && dx3 + dy3 <= 2) {
                    --result[3];
                }
            }
        }
    }

    // Subtract the number of 3x3 subrectangles containing 8 black cells
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            ll dx = abs(black_cells[i].first - black_cells[j].first);
            ll dy = abs(black_cells[i].second - black_cells[j].second);

            if (dx + dy <= 2) {
                --result[2];
            }
        }
    }

    // Subtract the number of 3x3 subrectangles containing 7 black cells
    for (int i = 0; i < N; ++i) {
        --result[1];
    }

    // Subtract the number of 3x3 subrectangles containing 6 black cells
    --result[0];

    // Print the results
    for (int j = 0; j <= 9; ++j) {
        cout << result[j] << '\n';
    }

    return 0;
}
