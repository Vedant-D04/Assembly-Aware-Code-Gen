#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;
const int MAXN = 100000 + 5;

ll dp[MAXN];
int N, T;
vector<int> D;

void init() {
    for (int i = 1; i <= N; i++) {
        dp[i] = 0;
    }
    dp[1] = 1;
}

bool cmp(int a, int b) {
    return a > b;
}

int main() {
    cin >> N >> T;
    D.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> D[i];
    }
    sort(D.begin(), D.end(), cmp);

    init();

    for (int i = 2; i <= N; i++) {
        for (int j = 1; j <= i; j++) {
            if (D[i - 1] >= D[j - 2] && i - j <= T) {
                dp[i] = (dp[i] + dp[j - 1]) % MOD;
            } else {
                break;
            }
        }
    }

    cout << dp[N] << endl;

    return 0;
}
