#include<cstdio>
using namespace std;
int n,m,flag[10005],a[10005],i,j,k,tot=0,ans;
int main()
{
    for(i=2;i<=10000;i++)
        flag[i]=1;
    for(i=2;i<=100;++i)
    {
        if(flag[i])
        {
            a[++tot]=i;
            for(j=i*i;j<=10000;j+=i)
                flag[j]=0;
        }
    }
    while(1)
    {
        scanf("%d",&n);
        if(n==0)break;
        ans=0;
        for(i=1;i<=tot;++i)
        {
            m=a[i];
            k=i+1;
            while(m<=n)
            {
                if(m==n){ans++;break;}
                m+=a[k++];
            }
        }
        printf("%d\n",ans);
    }
}
