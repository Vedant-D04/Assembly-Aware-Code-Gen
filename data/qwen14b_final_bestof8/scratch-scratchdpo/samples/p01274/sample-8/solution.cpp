#include <cstdio>
#include <cstring>
using namespace std;

const int maxn = 105;
int N, M, hp[maxn], mp[maxn];
char name[maxn][20], target[maxn][10];

int dp[maxn][maxn*maxn];

int main(){
    while(scanf("%d", &N) != EOF && N){
        for(int i=1; i<=N; i++){
            scanf("%d", &hp[i]);
        }
        scanf("%d", &M);
        for(int i=0; i<M; i++){
            scanf("%s%d%s%d", name[i], &mp[i], target[i], &hp[i+N]);
        }

        for(int i=0; i<=N; i++){
            for(int j=0; j<=N*N; j++){
                dp[i][j] = -1;
            }
        }
        dp[0][0] = 0;
        for(int i=1; i<=N; i++){
            for(int j=0; j<=N*N; j++){
                if(dp[i-1][j] == -1) continue;
                for(int k=0; k<M; k++){
                    if(target[k][0] == 'A'){
                        if(j + mp[k] <= N*N){
                            dp[i][j+mp[k]] = max(dp[i][j+mp[k]], dp[i-1][j] + hp[i+N]*N);
                        }
                    } else {
                        for(int l=1; l<=N; l++){
                            if(j + mp[k] <= N*N){
                                dp[i][j+mp[k]] = max(dp[i][j+mp[k]], dp[i-1][j] + hp[l]);
                            }
                        }
                    }
                }
            }
        }
        int ans = 1e9;
        for(int i=0; i<=N*N; i++){
            int sum = 0;
            for(int j=1; j<=N; j++){
                sum += hp[j];
            }
            if(dp[N][i] >= sum){
                ans = min(ans, i);
            }
        }
        printf("%d\n", ans);
    }
}
