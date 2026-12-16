#include <cstdio>
int n, A[100005], B[100005], C[100005];
int main(){
    scanf("%d", &n);
    for(int i=0;i<n;i++){
        scanf("%d%d%d", &A[i], &B[i], &C[i]);
    }
    int ans = 0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(A[i]>=B[j]) continue;
            for(int k=0;k<n;k++){
                if(B[j]>=C[k]) continue;
                ans++;
            }
        }
    }
    printf("%d", ans);
}
