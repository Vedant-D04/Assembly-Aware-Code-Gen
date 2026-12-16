#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <cstring>

using namespace std;

struct State {
    int hp[100];
    int mp;
};

bool operator<(const State& a, const State& b) {
    return a.mp > b.mp;
}

int main() {
    int n;
    while(cin >> n && n != 0) {
        vector<int> hp(n);
        for(int i = 0; i < n; ++i) {
            cin >> hp[i];
        }
        int m;
        cin >> m;
        vector<pair<string, tuple<int, string, int>>> spells(m);
        for(int i = 0; i < m; ++i) {
            cin >> spells[i].first >> get<0>(spells[i].second) >> get<1>(spells[i].second) >> get<2>(spells[i].second);
        }
        
        priority_queue<State> pq;
        State initial;
        memset(initial.hp, 0, sizeof(initial.hp));
        initial.mp = 0;
        pq.push(initial);
        
        int min_mp = -1;
        while(!pq.empty()) {
            State current = pq.top();
            pq.pop();
            
            if(current.mp >= min_mp && min_mp != -1) continue;
            
            bool all_dead = true;
            for(int i = 0; i < n; ++i) {
                if(hp[i] > current.hp[i]) {
                    all_dead = false;
                    break;
                }
            }
            if(all_dead) {
                min_mp = current.mp;
                continue;
            }
            
            for(int i = 0; i < m; ++i) {
                State next = current;
                int mp_cost = get<0>(spells[i].second);
                int damage = get<2>(spells[i].second);
                
                if(mp_cost + current.mp >= min_mp && min_mp != -1) continue;
                
                if(get<1>(spells[i].second) == "Single") {
                    for(int j = 0; j < n; ++j) {
                        if(hp[j] > next.hp[j]) {
                            next.hp[j] += damage;
                            if(next.hp[j] > hp[j]) next.hp[j] = hp[j];
                            next.mp += mp_cost;
                            pq.push(next);
                            next.hp[j] -= damage;
                            break;
                        }
                    }
                } else {
                    for(int j = 0; j < n; ++j) {
                        next.hp[j] += damage;
                        if(next.hp[j] > hp[j]) next.hp[j] = hp[j];
                    }
                    next.mp += mp_cost;
                    pq.push(next);
                }
            }
        }
        
        cout << min_mp << endl;
    }
    
    return 0;
}
