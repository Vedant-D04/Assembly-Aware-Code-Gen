#include<cstdio>
#include<algorithm>
using namespace std;
int n,h[5005],p[5005];
long long ans=0,sum;
bool cmp(int x,int y){
    return h[x]<h[y] || (h[x]==h[y] && p[x]>p[y]);
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d%d",&h[i],&p[i]);
    for(int i=1;i<=n;i++){
        int t=0;
        for(int j=1;j<=n;j++) if(p[j]) t++;
        for(int j=1;j<=n;j++) if(h[j]<=t && p[j]){
            sum+=p[j];
            ans++;
            p[j]=0;
        }
        for(int j=1;j<=n;j++) if(h[j]>t && p[j]) h[j]--;
    }
    printf("%lld\n",ans);
    return 0;
}
