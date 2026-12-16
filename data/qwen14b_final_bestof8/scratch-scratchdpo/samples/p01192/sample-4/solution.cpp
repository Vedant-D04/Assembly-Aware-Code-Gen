#include<cstdio>
#define MAXN 10005
#define INF 0x3f3f3f3f
int n, cnt, flag, ans[MAXN], tmp;
int main(){
    for(cnt = 1; scanf("%d", &n), n != 0; ++cnt){
        flag = 0;
        for(int i = 1; i <= n; ++i)
            scanf("%d", &ans[i]);
        for(int i = 1; i < MAXN && !flag; ++i){
            tmp = INF;
            for(int j = n; j > 0 && ans[j] <= i; --j)
                tmp = min(tmp, ans[j] + ans[i-ans[j]]);
            if(tmp >= INF){
                printf("Case #%d: Cannot pay some amount\n", cnt);
                flag = 1;
            }
            else
                ans[i] = tmp;
        }
        if(!flag){
            for(int i = 1; i < MAXN && !flag; ++i){
                tmp = INF;
                for(int j = n; j > 0 && ans[j] <= i; --j)
                    tmp = min(tmp, ans[j] + ans[i-ans[j]]);
                if(tmp != ans[i]){
                    printf("Case #%d: Cannot use greedy algorithm\n", cnt);
                    flag = 1;
                }
            }
            if(!flag)
                printf("Case #%d: OK\n", cnt);
        }
    }
}
