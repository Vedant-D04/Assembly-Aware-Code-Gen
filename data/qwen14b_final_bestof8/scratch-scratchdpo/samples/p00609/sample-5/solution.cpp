#include<cstdio>
#include<algorithm>
#define N 100010
using namespace std;
struct node
{
    int x,y;
}a[N],b[N];
int n,m,r;
int main()
{
    while(scanf("%d%d%d",&n,&m,&r)!=EOF)
    {
        if(n==0 && m==0) break;
        long long ans=0;
        for(int i=1;i<=n;i++)
            scanf("%d%d",&a[i].x,&a[i].y);
        for(int i=1;i<=m;i++)
            scanf("%d%d",&b[i].x,&b[i].y);
        sort(a+1,a+n+1);
        sort(b+1,b+m+1);
        for(int i=1,j=1;i<=n;i++)
        {
            int x=a[i].x,y=a[i].y;
            while(j<=m && b[j].x<x-r) j++;
            int k=j;
            while(k<=m && b[k].x<=x+r) k++;
            for(int l=j;l<k;l++)
                if((b[l].x-x)*(b[l].x-x)+(b[l].y-y)*(b[l].y-y)<=4*r*r)
                    ans++;
        }
        printf("%lld\n",ans);
    }
}
