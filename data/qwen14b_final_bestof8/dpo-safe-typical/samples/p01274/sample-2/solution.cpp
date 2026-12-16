#include <bits/stdc++.h>
#define INF 1e9
#define f first
#define s second
using namespace std;

typedef pair<int, int> P;
typedef long long ll;

int main(){
    int n, m, hp[101];
    
    while(cin >> n && n){
        for(int i = 0; i < n; ++i) cin >> hp[i];

        vector<P> single_spells, all_spells;
        cin >> m;
        for(int i = 0; i < m; ++i){
            string name, type;
            int cost, dam;
            cin >> name >> cost >> type >> dam;
            if(dam){
                if(type == "Single") single_spells.emplace_back(dam, cost);
                else all_spells.emplace_back(dam, cost);
            }
        }

        const int MAX_HP = 100000;
        int dp[2][MAX_HP + 10] = {};
        for(int i = 0; i < 2; ++i) for(int j = 1; j < MAX_HP + 10; ++j) dp[i][j] = INF;

        auto update_dp = [](int* dp, const vector<P>& spells) {
            for(const auto& [damage, cost] : spells){
                for(int j = damage; j <= MAX_HP; j += damage){
                    dp[j] = min(dp[j], dp[j - damage] + cost);
                }
            }
        };

        update_dp(dp[0], single_spells);
        update_dp(dp[1], all_spells);

        for(int i = 1; i < MAX_HP + 10; ++i) dp[1][i] = min(dp[1][i], dp[1][i - 1]);
        for(int i = 0; i < 2; ++i) for(int j = MAX_HP; j > 0; --j) dp[i][j - 1] = min(dp[i][j - 1], dp[i][j]);

        ll ans = INF;
        for(int i = 0; i <= MAX_HP; ++i){
            ll cost = dp[1][i];
            for(int j = 0; j < n; ++j) cost += dp[0][max(0, hp[j] - i)];
            ans = min(ans, cost);
        }
        cout << ans << '\n';
    }
    return 0;
}
