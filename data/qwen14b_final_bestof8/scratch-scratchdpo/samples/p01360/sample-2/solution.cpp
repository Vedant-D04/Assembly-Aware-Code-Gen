#include<cstdio>
using namespace std;
int main()
{
    int n,t=0;
    char s[100005];
    while((n=scanf("%s",s))!=EOF)
    {
        if(n==1&&s[0]=='#') break;
        int l=0,r=0,ans=0;
        for(int i=0;s[i];i++)
        {
            int x=s[i]-'0';
            if(x==1||x==3||x==9||x==7)
            {
                if(l==0)
                {
                    l=1;
                }
                else if(r==0)
                {
                    r=1;
                }
                else
                {
                    ans++;
                    if(l==1)
                    {
                        r=1;
                        l=0;
                    }
                    else
                    {
                        l=1;
                        r=0;
                    }
                }
            }
            else
            {
                if(r==0)
                {
                    r=1;
                }
                else if(l==0)
                {
                    l=1;
                }
                else
                {
                    ans++;
                    if(r==1)
                    {
                        l=1;
                        r=0;
                    }
                    else
                    {
                        r=1;
                        l=0;
                    }
                }
            }
        }
        printf("%d\n",ans);
    }
}
