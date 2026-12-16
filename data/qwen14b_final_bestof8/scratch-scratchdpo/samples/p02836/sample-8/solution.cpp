#include<cstdio>
#include<algorithm>
using namespace std;
int main()
{
    char s[110];
    int n,i,ans=0;
    scanf("%s",s+1);
    for(n=0;s[n+1];n++);
    for(i=1;i<=n/2;i++)
        if(s[i]!=s[n-i+1]) ans++;
    printf("%d\n",ans);
    return 0;
}
