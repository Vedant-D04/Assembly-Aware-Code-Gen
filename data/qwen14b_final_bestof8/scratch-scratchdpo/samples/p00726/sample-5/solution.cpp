#include<cstdio>
#include<cstring>
int n,m,i,j,k,l,t,tt,now,ans[1000005];
char s[105],a[1000005];
void deal(int &x,int &y)
{
    int t=1;
    x=y;
    for(i=y;i<=n&&s[i]<='9'&&s[i]>='0';i++)
        x=x*10+s[i]-'0';
    y=i;
}
void go(int &x,int &y)
{
    int t=1;
    x=y;
    while(y<=n&&s[y]!=')')
    {
        if(s[y]<='9'&&s[y]>='0')
        {
            int xx,yy;
            deal(xx,++y);
            for(k=t;k<=xx*k+t-1;k++)
                ans[k]=ans[k-t]+t;
            t=xx*t+t;
        }
        else
        {
            ans[t++]=s[y++];
        }
    }
    y++;
}
int main()
{
    while(1)
    {
        scanf("%s%d",s,&m);
        if(s[0]=='0'&&m==0)
            break;
        n=strlen(s);
        now=0;
        for(i=1;i<=n;)
        {
            if(s[i]<='9'&&s[i]>='0')
            {
                int x,y;
                deal(x,i);
                for(j=i;j<=n;j++)
                {
                    if(s[j]==')')
                    {
                        y=j;
                        break;
                    }
                }
                for(k=now;k<now+x*(y-i+1);k++)
                    ans[k]=ans[k-now]+now;
                go(now,k);
                i=y+1;
            }
            else
                ans[now++]=s[i++];
        }
        if(m>=now)
            printf("0\n");
        else
            printf("%c\n",ans[m]);
    }
    return 0;
}
