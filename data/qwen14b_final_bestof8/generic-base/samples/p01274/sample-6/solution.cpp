#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    int mp;
    bool all;
    int damage;
};

int dp[101][100001];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;

        vector<int> hp(N);
        for (int i = 0; i < N; ++i) cin >> hp[i];

        int M;
        cin >> M;
        vector<Spell> spells(M);
        for (int i = 0; i < M; ++i) {
            string name;
            cin >> name >> spells[i].mp >> name >> spells[i].damage;
            spells[i].all = (name == "All");
        }

        for (int i = 0; i <= N; ++i)
            for (int j = 0; j <= 100000; ++j)
                dp[i][j] = INT_MAX / 2;

        dp[0][0] = 0;

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                if (dp[i][j] == INT_MAX / 2) continue;
                for (const auto& spell : spells) {
                    if (spell.all) {
                        int new_hp = max(0, j - spell.damage * N);
                        dp[N][new_hp] = min(dp[N][new_hp], dp[i][j] + spell.mp);
                    } else {
                        for (int k = 0; k < N; ++k) {
                            int new_hp = max(0, hp[k] - spell.damage);
                            dp[k + 1][j] = min(dp[k + 1][j], dp[i][j] + spell.mp);
                        }
                    }
                }
            }
        }

        cout << dp[N][0] << '\n';
    }

    return 0;
}
