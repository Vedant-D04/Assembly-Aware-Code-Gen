#include<cstdio>
#include<cmath>
using namespace std;
int main()
{
    long long n;
    scanf("%lld",&n);
    int ans=0;
    for(int i=2;i<=sqrt(n);i++)
        if(n%i==0)
        {
            int t=1;
            while(n%i==0)
                n/=i,t++;
            ans+=t-1;
        }
    if(n>1) ans++;
    printf("%d",ans);
}
