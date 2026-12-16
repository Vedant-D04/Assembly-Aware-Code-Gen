#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target_all;
    int damage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; ++i) {
            cin >> hp[i];
        }

        int m;
        cin >> m;
        vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            cin >> spells[i].name >> spells[i].mp;
            string target;
            cin >> target >> spells[i].damage;
            spells[i].target_all = (target == "All");
        }

        // State will be represented as a bitmask of monster states
        // Each bit represents whether a monster is defeated (1) or not (0)
        const int MAX_STATES = 1 << n;
        vector<int> dp(MAX_STATES, INT_MAX);
        dp[0] = 0; // No magic power needed to defeat no monsters

        queue<pair<int, int>> q;
        q.emplace(0, 0); // {state, mp_used}

        while (!q.empty()) {
            auto [state, mp_used] = q.front();
            q.pop();

            if (dp[state] < mp_used) continue;

            for (const auto& spell : spells) {
                int new_state = state;
                int new_mp_used = mp_used + spell.mp;

                if (spell.target_all) {
                    for (int i = 0; i < n; ++i) {
                        if ((state & (1 << i)) == 0) {
                            if (hp[i] <= spell.damage) {
                                new_state |= (1 << i);
                            }
                        }
                    }
                } else {
                    for (int i = 0; i < n; ++i) {
                        if ((state & (1 << i)) == 0) {
                            if (hp[i] <= spell.damage) {
                                new_state |= (1 << i);
                                break;
                            }
                        }
                    }
                }

                if (new_state > state && dp[new_state] > new_mp_used) {
                    dp[new_state] = new_mp_used;
                    q.emplace(new_state, new_mp_used);
                }
            }
        }

        cout << dp[(1 << n) - 1] << '\n';
    }

    return 0;
}
