#include<cstdio>
#include<cstring>
using namespace std;
int n,tot;
char s[1000][10],ss[10];
int sp,flag;
void in()
{
    scanf("%d",&n);
    for(int i=0;i<=n;i++)scanf("%s",s[i]);
}
int getnum(char ss[],int sp)
{
    int tmp=0;
    while(ss[sp]>='0'&&ss[sp]<='9')
    {
        tmp=tmp*10+ss[sp]-'0';
        sp++;
    }
    return tmp;
}
int cmp(int a,int b)
{
    flag=0;
    int spa=0,spb=0;
    while(spa<strlen(s[a])&&spb<strlen(s[b]))
    {
        if(s[a][spa]<='9'&&s[a][spa]>='0')
        {
            if(s[b][spb]<='9'&&s[b][spb]>='0')
            {
                int na=getnum(s[a],spa);
                int nb=getnum(s[b],spb);
                if(na!=nb)return na-nb;
                else
                {
                    while(s[a][spa]<='9'&&s[a][spa]>='0')spa++;
                    while(s[b][spb]<='9'&&s[b][spb]>='0')spb++;
                }
            }
            else return -1;
        }
        else
        {
            if(!(s[b][spb]<='9'&&s[b][spb]>='0'))if(s[a][spa]!=s[b][spb])return s[a][spa]-s[b][spb];
            else{spa++;spb++;}
            else return 1;
        }
    }
    if(sp==strlen(s[b]))flag=1;
    return strlen(s[a])-strlen(s[b]);
}
void work()
{
    in();
    for(int i=1;i<=n;i++)
    {
        if(cmp(i,0)>0)printf("-\n");
        else printf("+\n");
    }
}
int main()
{
    work();
    return 0;
}
