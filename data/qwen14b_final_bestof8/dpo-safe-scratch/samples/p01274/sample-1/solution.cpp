#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

bool compare(const Spell &a, const Spell &b) {
    return a.damage > b.damage;
}

int main() {
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;
        
        vector<int> hp(N);
        for (int i = 0; i < N; ++i) {
            cin >> hp[i];
        }
        
        int M;
        cin >> M;
        vector<Spell> spells(M);
        for (int i = 0; i < M; ++i) {
            cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }
        
        // Sort spells by damage in descending order
        sort(spells.begin(), spells.end(), compare);
        
        int total_mp = INT_MAX;
        vector<int> current_hp = hp;
        
        // Try all combinations of spells
        for (int mask = 0; mask < (1 << M); ++mask) {
            int used_mp = 0;
            vector<int> temp_hp = current_hp;
            
            bool valid = true;
            for (int i = 0; i < M; ++i) {
                if (mask & (1 << i)) {
                    used_mp += spells[i].mp;
                    if (spells[i].target == "Single") {
                        bool found = false;
                        for (int j = 0; j < N; ++j) {
                            if (temp_hp[j] > 0) {
                                temp_hp[j] -= spells[i].damage;
                                if (temp_hp[j] <= 0) {
                                    temp_hp[j] = 0;
                                }
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            valid = false;
                            break;
                        }
                    } else if (spells[i].target == "All") {
                        for (int j = 0; j < N; ++j) {
                            temp_hp[j] -= spells[i].damage;
                            if (temp_hp[j] <= 0) {
                                temp_hp[j] = 0;
                            }
                        }
                    }
                }
            }
            
            if (valid && count(temp_hp.begin(), temp_hp.end(), 0) == N) {
                total_mp = min(total_mp, used_mp);
            }
        }
        
        cout << total_mp << endl;
    }
    
    return 0;
}
