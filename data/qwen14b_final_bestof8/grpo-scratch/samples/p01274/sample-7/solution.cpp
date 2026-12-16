#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target; // true for All, false for Single
    int damage;
};

int dp[101][100001];

int solve(const vector<int>& hp, const vector<Spell>& spells, int n, int sum_hp) {
    if (sum_hp <= 0) return 0;
    if (n == 0) return INT_MAX / 2;

    int& result = dp[n][sum_hp];
    if (result != -1) return result;

    result = INT_MAX / 2;

    for (const auto& spell : spells) {
        if (spell.target) { // All
            if (spell.damage >= sum_hp) {
                result = min(result, spell.mp);
            }
        } else { // Single
            for (int i = 0; i < n; ++i) {
                if (spell.damage >= hp[i]) {
                    vector<int> new_hp(hp);
                    new_hp.erase(new_hp.begin() + i);
                    result = min(result, spell.mp + solve(new_hp, spells, n - 1, sum_hp - hp[i]));
                }
            }
        }
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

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
            cin >> target;
            spells[i].target = (target == "All");
            cin >> spells[i].damage;
        }

        int sum_hp = accumulate(hp.begin(), hp.end(), 0);
        memset(dp, -1, sizeof(dp));
        int result = solve(hp, spells, n, sum_hp);
        cout << result << "\n";
    }

    return 0;
}
