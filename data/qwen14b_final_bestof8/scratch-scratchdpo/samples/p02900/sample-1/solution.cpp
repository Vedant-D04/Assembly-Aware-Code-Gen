#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
int pri[100],n,m,vis[100],p;
ll a,b,ans=1;
inline ll gcd(ll x,ll y)
{
    if(!y)return x;
    else return gcd(y,x%y);
}
inline ll sqr(ll x)
{
    return x*x;
}
inline ll getmax(ll x,ll y)
{
    return x>y?x:y;
}
inline void solve()
{
    for(int i=1;i<=n;i++)
        if(!vis[i])
        {
            int j=1;
            ll ans1=1;
            while(sqr(pri[i])<=x/pri[i])
            {
                if(x%(sqr(pri[i]))==0)j++;
                else break;
                x/=pri[i];
                ans1*=pri[i];
            }
            if(x!=1)j++,ans1*=x;
            ans*=getmax(j,1);
            for(int k=i+1;k<=n;k++)
                if(ans1%pri[k]==0)vis[k]=1;
        }
}
int main()
{
    scanf("%lld%lld",&a,&b);
    ll t=gcd(a,b);
    for(int i=2;i<=t/i;i++)
        if(t%i==0)
        {
            pri[++n]=i;
            while(t%i==0)t/=i;
        }
    if(t!=1)pri[++n]=t;
    solve();
    printf("%lld",ans);
    return 0;
}
