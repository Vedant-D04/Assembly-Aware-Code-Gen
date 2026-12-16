#include <cstdio>
#include <cstring>

int n,m;
int f[100005];

int find(int x)
{
    return f[x]==x?x:f[x]=find(f[x]);
}

int main()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)f[i]=i;
    while(m--)
    {
        int l,r,d;
        scanf("%d%d%d",&l,&r,&d);
        int fx=find(l),fy=find(r);
        if(fx==fy)
        {
            if(d!=0)printf("No\n");
        }
        else
        {
            f[fx]=fy;
        }
    }
    printf("Yes\n");
}
