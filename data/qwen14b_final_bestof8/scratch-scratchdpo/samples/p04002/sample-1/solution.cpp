#include<cstdio>
using namespace std;
typedef long long ll;
ll h,w,n,x,y;
ll ans[10],a[300001],b[300001],c,d,e,i,j,k,l,m,t;
int main(){
    scanf("%lld%lld%lld",&h,&w,&n);
    for(i=1;i<=n;++i){
        scanf("%lld%lld",&a[i],&b[i]);
        ++ans[b[i]];
    }
    for(i=1;i<=n;++i){
        k=a[i]-1;
        l=a[i]+1;
        m=b[i]-1;
        t=b[i]+1;
        if(k>=1&&m>=1){
            ++ans[(t<=w?ans[t]:0)+(l<=h?ans[l]:0)-ans[b[i]]-((m<=w)&&(l<=h)?ans[m]:0)];
        }
        if(k>=1&&t<=w){
            ++ans[(m>=1?ans[m]:0)+(l<=h?ans[l]:0)-ans[b[i]]-((m>=1)&&(l<=h)?ans[m]:0)];
        }
        if(l<=h&&m>=1){
            ++ans[(t<=w?ans[t]:0)+(k>=1?ans[k]:0)-ans[b[i]]-((m>=1)&&(k>=1)?ans[m]:0)];
        }
        if(l<=h&&t<=w){
            ++ans[(m>=1?ans[m]:0)+(k>=1?ans[k]:0)-ans[b[i]]-((m>=1)&&(k>=1)?ans[m]:0)];
        }
    }
    for(i=0;i<=9;++i){
        printf("%lld\n",ans[i]);
    }
}
