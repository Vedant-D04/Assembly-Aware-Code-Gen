#include<cstdio>
#include<algorithm>
using namespace std;
int main()
{
    char t[1005],p[1005];
    int i,j,tl,pl;
    scanf("%s%s",t,p);
    tl=strlen(t); pl=strlen(p);
    for(i=0;i<=tl-pl;i++)
        if(strncmp(&t[i],p,pl)==0) printf("%d\n",i);
}
