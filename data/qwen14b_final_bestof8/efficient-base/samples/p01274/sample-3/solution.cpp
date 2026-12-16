#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool all;
    int damage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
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
            spells[i].all = (target == "All");
        }

        priority_queue<pair<int, vector<int>>, vector<pair<int, vector<int>>>, greater<>> pq;
        pq.push({0, hp});

        while (!pq.empty()) {
            auto [mp, curr_hp] = pq.top();
            pq.pop();

            bool all_defeated = true;
            for (int h : curr_hp) {
                if (h > 0) {
                    all_defeated = false;
                    break;
                }
            }
            if (all_defeated) {
                cout << mp << '\n';
                break;
            }

            for (const auto& spell : spells) {
                vector<int> new_hp = curr_hp;
                if (spell.all) {
                    for (auto& h : new_hp) {
                        h -= spell.damage;
                    }
                } else {
                    for (int i = 0; i < n; ++i) {
                        if (new_hp[i] > 0) {
                            new_hp[i] -= spell.damage;
                            break;
                        }
                    }
                }
                pq.push({mp + spell.mp, new_hp});
            }
        }
    }

    return 0;
}
