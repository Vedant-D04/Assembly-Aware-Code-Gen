#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

typedef long long ll;

const int MAXN = 50;
const int MAXV = 50;

ll dp[MAXN + 1][MAXV + 1][MAXV + 1];

int main() {
    int N;
    cin >> N;
    vector<int> a(N), b(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> b[i];
    }

    // Initialize dp array with a large value
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= MAXV; ++j) {
            for (int k = 0; k <= MAXV; ++k) {
                dp[i][j][k] = LLONG_MAX;
            }
        }
    }
    dp[0][0][0] = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= MAXV; ++j) {
            for (int k = 0; k <= MAXV; ++k) {
                if (dp[i][j][k] == LLONG_MAX) continue;
                for (int l = 1; l <= MAXV; ++l) {
                    ll cost = (1LL << l);
                    int new_j = j;
                    int new_k = k;
                    if (a[i] % l != b[i]) {
                        new_j = (a[i] % l);
                        new_k = b[i];
                    }
                    dp[i + 1][new_j][new_k] = min(dp[i + 1][new_j][new_k], dp[i][j][k] + cost);
                }
            }
        }
    }

    ll result = LLONG_MAX;
    for (int j = 0; j <= MAXV; ++j) {
        for (int k = 0; k <= MAXV; ++k) {
            result = min(result, dp[N][j][k]);
        }
    }

    if (result == LLONG_MAX) {
        cout << -1 << endl;
    } else {
        cout << result << endl;
    }

    return 0;
}
