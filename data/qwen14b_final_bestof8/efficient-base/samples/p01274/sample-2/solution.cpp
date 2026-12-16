#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

typedef pair<int, int> pii;

struct Spell {
    string name;
    int mp;
    bool is_all;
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
            cin >> spells[i].name >> spells[i].mp >> spells[i].is_all >> spells[i].damage;
        }

        priority_queue<pii, vector<pii>, greater<pii>> pq;
        pq.emplace(0, 0); // {mp_used, index}

        vector<bool> visited(1 << n, false);
        while (!pq.empty()) {
            auto [mp_used, state] = pq.top();
            pq.pop();

            if (visited[state]) continue;
            visited[state] = true;

            if (state == (1 << n) - 1) {
                cout << mp_used << '\n';
                break;
            }

            for (const auto& spell : spells) {
                int new_state = state;
                for (int i = 0; i < n; ++i) {
                    if ((state & (1 << i)) == 0) {
                        int new_hp = hp[i] - spell.damage;
                        if (new_hp <= 0) {
                            new_state |= (1 << i);
                        } else if (spell.is_all) {
                            break;
                        }
                    }
                }

                if (new_state != state) {
                    pq.emplace(mp_used + spell.mp, new_state);
                }
            }
        }
    }

    return 0;
}
