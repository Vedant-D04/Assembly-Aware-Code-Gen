#include<cstdio>
using namespace std;
typedef long long LL;
struct point
{
    LL x,y;
};
point a[100010],b[100010];
LL n,m,r;
LL dis(LL x1,LL y1,LL x2,LL y2)
{
    return (x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
}
int main()
{
    while(1)
    {
        scanf("%lld%lld%lld",&n,&m,&r);
        if(n==0&&m==0)break;
        r=r*r;
        LL ans=0;
        for(int i=1;i<=n;i++)scanf("%lld%lld",&a[i].x,&a[i].y);
        for(int i=1;i<=m;i++)scanf("%lld%lld",&b[i].x,&b[i].y);
        for(int i=1;i<=n;i++)
            for(int j=1;j<=m;j++)
                if(dis(a[i].x,a[i].y,b[j].x,b[j].y)<=r)
                {
                    ans++;
                    break;
                }
        printf("%lld\n",ans);
    }
    return 0;
}
