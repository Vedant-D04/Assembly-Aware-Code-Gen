#include<cstdio>
using namespace std;
int main()
{
    int n=151200;
    int c[151201],t[151201];
    c[0]=0;t[0]=0;
    for(int i=1;i*i*i<=151200;++i)
        c[i*i*i]=i*i*i;
    for(int i=1;i*(i+1)*(i+2)/6<=151200;++i)
        t[i*(i+1)*(i+2)/6]=i*(i+1)*(i+2)/6;
    for(int i=1;i<=151200;++i)
    {
        if(c[i]==0)c[i]=c[i-1];
        else if(t[i]==0)t[i]=t[i-1];
        else if(c[i]!=0&&t[i]!=0)c[i]=max(c[i],c[i-t[i]]+t[i]);
    }
    while(scanf("%d",&n)==1&&n!=0)
        printf("%d\n",c[n]);
}
