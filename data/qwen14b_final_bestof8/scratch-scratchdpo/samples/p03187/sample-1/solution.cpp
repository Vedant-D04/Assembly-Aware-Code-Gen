#include<stdio.h>
#define LL long long
int main()
{
    LL l,n,i,d,r=0;
    scanf("%lld%lld",&l,&n);
    LL x[n+1];
    for(i=0;i<n;i++)
        scanf("%lld",&x[i]);
    x[n]=l;
    for(i=0;i<n;i++)
    {
        d=x[i]-x[i-1];
        if(d>l-d)
            d=l-d;
        r+=d;
    }
    printf("%lld\n",r);
    return 0;
}
