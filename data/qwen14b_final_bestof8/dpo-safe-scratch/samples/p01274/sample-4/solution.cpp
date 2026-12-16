#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool is_all;
    int damage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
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
            cin >> spells[i].name >> spells[i].mp >> spells[i].is_all >> spells[i].damage;
        }
        
        // Dynamic programming approach
        const int INF = 1e9;
        vector<vector<int>> dp(N + 1, vector<int>(100001, INF));
        dp[0][0] = 0;
        
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                if (dp[i][j] == INF) continue;
                
                for (const auto& spell : spells) {
                    int new_hp = j + spell.damage;
                    if (spell.is_all) {
                        if (new_hp >= 100000) {
                            dp[N][100000] = min(dp[N][100000], dp[i][j] + spell.mp);
                        } else {
                            dp[i + 1][new_hp] = min(dp[i + 1][new_hp], dp[i][j] + spell.mp);
                        }
                    } else {
                        for (int k = 0; k < N; ++k) {
                            if (hp[k] > 0 && j + spell.damage >= hp[k]) {
                                dp[i + 1][j + spell.damage] = min(dp[i + 1][j + spell.damage], dp[i][j] + spell.mp);
                            }
                        }
                    }
                }
            }
        }
        
        cout << dp[N][100000] << "\n";
    }
    
    return 0;
}
