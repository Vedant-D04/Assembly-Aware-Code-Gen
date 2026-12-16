#include <cstdio>
#define MAXN 32768
bool is_prime[MAXN];
int main()
{
    int i,j,n;
    for(i=0;i<MAXN;i++)is_prime[i]=true;
    is_prime[0]=is_prime[1]=false;
    for(i=2;i*i<MAXN;i++)
        if(is_prime[i])
            for(j=i*i;j<MAXN;j+=i)
                is_prime[j]=false;
    while(scanf("%d",&n)!=EOF)
    {
        if(n==0)break;
        int ans=0;
        for(i=2;i<=n/2;i++)
            if(is_prime[i]&&is_prime[n-i])ans++;
        printf("%d\n",ans);
    }
}
