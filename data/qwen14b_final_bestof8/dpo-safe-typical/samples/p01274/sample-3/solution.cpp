#include <bits/stdc++.h>
#define INF 1e9
using namespace std;

int main(){
    int n, m, hp[101];
    
    while(cin >> n && n){
        for(int i = 0; i < n; ++i) cin >> hp[i];

        int mg[2][100][2] = {};
        cin >> m;
        for(int i = 0, cost, dam; i < m; ++i){
            string name, type;
            cin >> name >> cost >> type >> dam;
            if(dam) mg[type == "All"][mg[type == "All"][0][0]++] = {dam, cost};
        }

        int dp[2][10001] = {};
        for(int i = 0; i < 2; ++i) for(int j = 1; j < 10001; ++j) dp[i][j] = INF;
        
        for(int k = 0; k < 2; ++k){
            for(int i = 0; i < mg[k][0][0]; ++i){
                int dam = mg[k][i + 1][0], cost = mg[k][i + 1][1];
                for(int j = dam; j <= 10000; j += dam) dp[k][j] = min(dp[k][j], dp[k][j - dam] + cost);
            }
        }
        
        for(int i = 0; i < 2; ++i) for(int j = 9999; j >= 0; --j) dp[i][j] = min(dp[i][j], dp[i][j + 1]);
        
        double ans = INF;
        for(int i = 0; i <= 10000; ++i){
            double cost = dp[1][i];
            for(int j = 0; j < n; ++j) cost += dp[0][max(0, hp[j] - i)];
            ans = min(ans, cost);
        }
        printf("%.0f\n", ans);
    }
    return 0;
}
