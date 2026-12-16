#include<cstdio>
int n,i,j,ans,a[10001];
bool b[10001];
int main()
{
    for(i=2;i<=10000;++i)
    {
        if(!b[i])
        {
            a[++a[0]]=i;
            for(j=i+i;j<=10000;j+=i) b[j]=1;
        }
    }
    while(scanf("%d",&n),n)
    {
        ans=0;
        for(i=1;i<=a[0]&&a[i]<=n;++i)
        {
            int s=a[i];
            for(j=i+1;j<=a[0]&&s+a[j]<=n;++j) s+=a[j];
            if(s==n) ++ans;
        }
        printf("%d\n",ans);
    }
    return 0;
}
