#include <bits/stdc++.h>
#define INF 1e9
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; ++i) cin >> hp[i];

        int m;
        cin >> m;
        vector<pair<int, int>> single_spells;
        vector<pair<int, int>> all_spells;
        for (int i = 0; i < m; ++i) {
            string name;
            int mp, damage;
            string target;
            cin >> name >> mp >> target >> damage;
            if (damage > 0) {
                if (target == "Single") single_spells.emplace_back(damage, mp);
                else all_spells.emplace_back(damage, mp);
            }
        }

        const int MAX_HP = 100000;
        vector<int> dp_single(MAX_HP + 1, INF);
        vector<int> dp_all(MAX_HP + 1, INF);
        dp_single[0] = 0;
        dp_all[0] = 0;

        for (auto [damage, mp] : single_spells) {
            for (int i = damage; i <= MAX_HP; i += damage) {
                dp_single[i] = min(dp_single[i], dp_single[i - damage] + mp);
            }
        }

        for (auto [damage, mp] : all_spells) {
            for (int i = damage; i <= MAX_HP; i += damage) {
                dp_all[i] = min(dp_all[i], dp_all[i - damage] + mp);
            }
        }

        for (int i = 1; i <= MAX_HP; ++i) {
            dp_single[i] = min(dp_single[i], dp_single[i - 1] + 1);
            dp_all[i] = min(dp_all[i], dp_all[i - 1] + 1);
        }

        int ans = INF;
        for (int i = 0; i <= MAX_HP; ++i) {
            int total_mp = dp_all[i];
            for (int j = 0; j < n; ++j) {
                total_mp += dp_single[max(0, hp[j] - i)];
            }
            ans = min(ans, total_mp);
        }

        cout << ans << '\n';
    }
    return 0;
}
