#include <bits/stdc++.h>
#define INF 1e9
#define N 100000
using namespace std;

struct Spell {
    int damage;
    int cost;
};

int main() {
    int n, m, hp[101];
    
    while(cin >> n && n) {
        for(int i = 0; i < n; i++) cin >> hp[i];

        Spell mg[2][100]; // Assuming no more than 100 spells of each type
        cin >> m;
        int singleCount = 0, allCount = 0;
        for(int i = 0; i < m; i++) {
            string name, type;
            int cost, damage;
            cin >> name >> cost >> type >> damage;
            if(damage) {
                if(type == "All") {
                    mg[1][allCount++] = {damage, cost};
                } else {
                    mg[0][singleCount++] = {damage, cost};
                }
            }
        }

        int dp[2][N + 10] = {};
        for(int i = 0; i < 2; i++) for(int j = 1; j < N + 10; j++) dp[i][j] = INF;

        for(int k = 0; k < 2; k++) {
            for(int i = 0; i < (k ? allCount : singleCount); i++) {
                for(int j = mg[k][i].damage; j <= (N / mg[k][i].damage + 1) * mg[k][i].damage; j += mg[k][i].damage) {
                    dp[k][min(N, j)] = min(dp[k][min(N, j)], dp[k][j - mg[k][i].damage] + mg[k][i].cost);
                }
            }
        }

        for(int i = 0; i < 2; i++) {
            for(int j = N; j >= 0; j--) dp[i][j] = min(dp[i][j], dp[i][j + 1]);
        }

        long long ans = INF;
        for(int i = 0; i <= N; i++) {
            long long cost = dp[1][i];
            for(int j = 0; j < n; j++) cost += dp[0][max(0, hp[j] - i)];
            ans = min(ans, cost);
        }
        cout << ans << '\n';
    }
    return 0;
}
