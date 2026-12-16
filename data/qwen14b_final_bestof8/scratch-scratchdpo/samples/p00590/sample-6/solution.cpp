#include<cstdio>
using namespace std;
bool p[10005];
int n,tot=0;
void init()
{
    for(int i=2;i<=10000;i++)
    {
        if(!p[i])
        {
            tot++;
            for(int j=i+i;j<=10000;j+=i)
                p[j]=true;
        }
    }
}
int main()
{
    init();
    while(scanf("%d",&n)!=EOF)
    {
        int ans=0;
        if(n==1)
        {
            printf("0\n");
            continue;
        }
        if(n%2)
            ans+=(tot-(n/2+1))+1;
        else
            ans+=tot-(n/2);
        printf("%d\n",ans);
    }
}
