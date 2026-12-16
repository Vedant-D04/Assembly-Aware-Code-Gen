#include<cstdio>
#include<cmath>
int main()
{
    int i,j,k,t;
    long n,m,p,q;
    long a[20000];
    a[0]=0;
    a[1]=0;
    a[2]=1;
    for(i=3;i<=32768;i++)
    {
        k=0;
        for(j=2;j<=sqrt(i);j++)
        {
            if((i%j)==0)
            {
                k=1;
                break;
            }
        }
        if(k==0)
            a[i]=1;
        else
            a[i]=0;
    }
    while(scanf("%ld",&n)!=EOF)
    {
        if(n==0)break;
        p=0;
        for(m=2;m<n/2+1;m++)
        {
            if(a[m]==1&&a[n-m]==1)
                p++;
        }
        printf("%ld\n",p);
    }
    return 0;
}
