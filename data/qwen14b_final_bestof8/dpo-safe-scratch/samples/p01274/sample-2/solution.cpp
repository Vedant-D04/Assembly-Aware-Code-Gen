#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

struct State {
    int hp;
    int mp;
    int cost;
};

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; ++i) cin >> hp[i];
        
        int m;
        cin >> m;
        vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }
        
        priority_queue<State, vector<State>, greater<State>> pq;
        unordered_map<string, int> min_cost;
        
        pq.push({0, 0, 0});
        min_cost["0"] = 0;
        
        while (!pq.empty()) {
            State current = pq.top();
            pq.pop();
            
            if (current.hp == (1 << n) - 1) {
                cout << current.cost << endl;
                break;
            }
            
            for (const auto& spell : spells) {
                int new_hp = current.hp;
                int new_mp = current.mp + spell.mp;
                int new_cost = current.cost + spell.mp;
                
                for (int i = 0; i < n; ++i) {
                    if ((new_hp & (1 << i)) == 0) {
                        if (spell.target == "Single") {
                            if (hp[i] <= spell.damage) {
                                new_hp |= (1 << i);
                            }
                        } else if (spell.target == "All") {
                            if (hp[i] <= spell.damage) {
                                new_hp |= (1 << i);
                            }
                        }
                    }
                }
                
                string key = to_string(new_hp) + "-" + to_string(new_mp);
                if (min_cost.find(key) == min_cost.end() || min_cost[key] > new_cost) {
                    min_cost[key] = new_cost;
                    pq.push({new_hp, new_mp, new_cost});
                }
            }
        }
    }
    
    return 0;
}
