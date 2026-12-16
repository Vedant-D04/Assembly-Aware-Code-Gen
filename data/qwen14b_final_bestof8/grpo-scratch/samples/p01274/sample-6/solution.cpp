#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

int main() {
    int N;
    while (cin >> N) {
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
        
        // Dynamic programming approach
        vector<vector<int>> dp(N + 1, vector<int>(100001, 1e9)); // dp[i][j] = min mp to defeat first i monsters with total hp <= j
        dp[0][0] = 0;
        
        for (int i = 1; i <= N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                for (const auto& spell : spells) {
                    if (spell.target == "Single") {
                        if (j >= spell.damage && hp[i-1] > 0) {
                            dp[i][j] = min(dp[i][j], dp[i-1][j - spell.damage] + spell.mp);
                        }
                    } else {
                        if (j >= spell.damage * i) {
                            dp[i][j] = min(dp[i][j], dp[i-1][j - spell.damage * i] + spell.mp);
                        }
                    }
                }
            }
        }
        
        int result = 1e9;
        for (int j = 0; j <= 100000; ++j) {
            if (dp[N][j] < 1e9) {
                result = min(result, dp[N][j]);
            }
        }
        
        cout << result << endl;
    }
    
    return 0;
}
