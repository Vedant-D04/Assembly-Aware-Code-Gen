#include<cstdio>
using namespace std;
int s[100005];
int main()
{
    int i,j,n,cnt;
    for(i=2;i<=100000;i++)
    {
        if(!s[i])
            for(j=i+i;j<=100000;j+=i)
                s[j]=1;
    }
    while(scanf("%d",&n)&&n)
    {
        cnt=0;
        for(i=2;i<=n/2;i++)
            if(!s[i]&&!s[n-i])
                cnt++;
        printf("%d\n",cnt);
    }
}
