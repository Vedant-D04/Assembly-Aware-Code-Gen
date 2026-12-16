#include<cstdio>
int main()
{
    int i,j,k,a,n=151200;
    int f[151201]={0};
    for(i=0;i<=n;i++)
        f[i]=i;
    for(i=1;i*i*i<=n;i++)
        for(j=1;j*(j+1)*(j+2)/6<=n;j++)
            if(f[i*i*i+j*(j+1)*(j+2)/6]>i*i*i+j*(j+1)*(j+2)/6)
                f[i*i*i+j*(j+1)*(j+2)/6]=i*i*i+j*(j+1)*(j+2)/6;
    while(scanf("%d",&a)!=EOF)
    {
        if(a==0)break;
        printf("%d\n",f[a]);
    }
}
