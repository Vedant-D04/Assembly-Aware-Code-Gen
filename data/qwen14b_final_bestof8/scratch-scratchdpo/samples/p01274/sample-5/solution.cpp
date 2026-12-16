#include <cstdio>
#include <cstring>
#include <cmath>

const int INF = 1e9 + 7;

int n;
int hp[101];
int m;
char name[101][17];
int mp[101];
char target[101][6];
int damage[101];

int dp[101][101];

int main() {
	while (scanf("%d", &n) && n) {
		for (int i = 1; i <= n; i++) scanf("%d", &hp[i]);
		scanf("%d", &m);
		for (int i = 1; i <= m; i++) {
			scanf("%s%d%s%d", name[i], &mp[i], target[i], &damage[i]);
		}
		
		memset(dp, -1, sizeof(dp));
		dp[0][0] = 0;
		
		for (int i = 1; i <= n; i++) {
			for (int j = 0; j <= m; j++) {
				if (dp[i-1][j] == -1) continue;
				
				for (int k = 1; k <= m; k++) {
					if (target[k][0] == 'S') {
						int ni = i - 1;
						int nhp = hp[ni] - damage[k];
						if (nhp <= 0) {
							if (dp[i][j+k] == -1 || dp[i][j+k] > dp[i-1][j] + mp[k]) {
								dp[i][j+k] = dp[i-1][j] + mp[k];
							}
						} else {
							hp[ni] = nhp;
							if (dp[i][j+k] == -1 || dp[i][j+k] > dp[i-1][j] + mp[k]) {
								dp[i][j+k] = dp[i-1][j] + mp[k];
							}
							hp[ni] = nhp + damage[k];
						}
					} else {
						bool flag = false;
						for (int l = 1; l <= n; l++) {
							if (hp[l] > 0) {
								hp[l] -= damage[k];
								if (hp[l] <= 0) flag = true;
							}
						}
						if (flag) {
							if (dp[i][j+k] == -1 || dp[i][j+k] > dp[i-1][j] + mp[k]) {
								dp[i][j+k] = dp[i-1][j] + mp[k];
							}
						} else {
							if (dp[i][j+k] == -1 || dp[i][j+k] > dp[i-1][j] + mp[k]) {
								dp[i][j+k] = dp[i-1][j] + mp[k];
							}
						}
						for (int l = 1; l <= n; l++) {
							if (hp[l] > 0) {
								hp[l] += damage[k];
							}
						}
					}
				}
			}
		}
		
		int ans = INF;
		for (int i = 0; i <= m*n; i++) {
			if (dp[n][i] != -1) {
				ans = std::min(ans, dp[n][i]);
			}
		}
		
		printf("%d\n", ans);
	}
	
	return 0;
}
