#include <bits/stdc++.h>
#define INF 1e9
#define MAX_MONSTERS 100
#define MAX_HP 100000
using namespace std;
typedef long long ll;

int main(){
    int n, m, hp[MAX_MONSTERS + 1];
    int single_spells[MAX_MONSTERS + 1][2]; // [damage][cost]
    int all_spells[MAX_MONSTERS + 1][2]; // [damage][cost]

    while(cin >> n && n > 0){
        for(int i = 0; i < n; ++i) cin >> hp[i];

        cin >> m;
        int single_count = 0, all_count = 0;
        for(int i = 0; i < m; ++i){
            string name;
            int cost, damage;
            string target;
            cin >> name >> cost >> target >> damage;
            if(damage == 0) continue;
            if(target == "Single"){
                single_spells[single_count][0] = damage;
                single_spells[single_count++][1] = cost;
            } else {
                all_spells[all_count][0] = damage;
                all_spells[all_count++][1] = cost;
            }
        }

        int dp[2][MAX_HP + 10] = {};
        for(int i = 0; i < 2; ++i) for(int j = 1; j <= MAX_HP + 10; ++j) dp[i][j] = INF;
        
        for(int k = 0; k < 2; ++k){
            for(int i = 0; i < (k ? all_count : single_count); ++i){
                int damage = (k ? all_spells[i][0] : single_spells[i][0]);
                int cost = (k ? all_spells[i][1] : single_spells[i][1]);
                for(int j = damage; j <= MAX_HP + 10; j += damage){
                    dp[k][j] = min(dp[k][j], dp[k][j - damage] + cost);
                }
            }
        }

        for(int i = 0; i < 2; ++i){
            for(int j = MAX_HP; j >= 0; --j){
                dp[i][j] = min(dp[i][j], dp[i][j + 1]);
            }
        }

        ll ans = INF;
        for(int i = 0; i <= MAX_HP; ++i){
            ll cost = dp[1][i];
            for(int j = 0; j < n; ++j){
                cost += dp[0][max(0, hp[j] - i)];
            }
            ans = min(ans, cost);
        }
        cout << ans << '\n';
    }
    return 0;
}
