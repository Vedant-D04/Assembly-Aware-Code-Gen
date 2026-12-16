#include<cstdio>
using namespace std;
int main()
{
    int i,j,n,m=0,a[256],b[256];
    for(i=2;i<256;++i)
    {
        a[i]=1;
        b[i]=1;
    }
    for(i=2;i<256;++i)
        for(j=i*2;j<256;j+=i)
            a[j]=0;
    for(i=2;i<256;++i)
        for(j=i;j<256;++j)
            if(a[i]&&a[j]&&i+j<=256)
                ++b[i+j];
    while(scanf("%d",&n)&&n!=0)
    {
        printf("%d\n",b[n]);
    }
}
