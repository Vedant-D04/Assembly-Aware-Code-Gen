#include<cstdio>
#include<cstring>
char s[110];
int n,i,j,k,l,t,a,b,c,d,e,f,g,h;
void gao(int x,int y)
{
    if(x==y)return;
    if(s[x]=='(')for(t=x+1;;t++)if(s[t]==')')break;
    else if(s[t]>='0'&&s[t]<='9')for(c=t+1;;c++)if(s[c]<'0'||s[c]>'9')break;
    else c++;
    if(s[x]!='(')gao(x+1,y);
    else{
        for(c=x+1;;c++)if(s[c]<'0'||s[c]>'9')break;
        else c++;
        a=atoi(s+x+1);
        b=atoi(s+c);
        for(i=0;i<a;i++)gao(c+1,t);
        x=c-1;
    }
}
int main()
{
    while(scanf("%s%d",s,&n)!=EOF&&strcmp(s,"0")!=0){
        l=strlen(s);
        for(i=0;i<l;i++)if(s[i]=='(')for(j=i+1;;j++)if(s[j]==')')break;
        else if(s[j]>='0'&&s[j]<='9')for(k=j+1;;k++)if(s[k]<'0'||s[k]>'9')break;
        else k++;
        if(n>=0&&n<atoi(s+k))printf("%c\n",s[k+n]);
        else{
            for(i=0;i<l;i++)if(s[i]=='(')for(j=i+1;;j++)if(s[j]==')')break;
            else if(s[j]>='0'&&s[j]<='9')for(k=j+1;;k++)if(s[k]<'0'||s[k]>'9')break;
            else k++;
            gao(0,l);
            printf("%c\n",s[n]);
        }
    }
    return 0;
}
