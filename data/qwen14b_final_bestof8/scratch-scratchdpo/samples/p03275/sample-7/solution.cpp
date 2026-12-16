#include<cstdio>
#include<algorithm>
using namespace std;
int a[100001],b[100001];
int main()
{
    int n,i,j,k,t,mid,ans;
    scanf("%d",&n);
    for(i=1;i<=n;i++)
        scanf("%d",&a[i]);
    for(i=1;i<=n;i++)
    {
        t=0;
        for(j=i;j<=n;j++)
        {
            b[++t]=a[j];
            if(t&1)
                ans=b[t/2+1];
            else
            {
                mid=(b[t/2]+b[t/2+1])/2;
                if(mid<b[t/2])
                    swap(b[t/2],b[t/2+1]);
                ans=b[t/2];
            }
        }
    }
    printf("%d\n",ans);
}
