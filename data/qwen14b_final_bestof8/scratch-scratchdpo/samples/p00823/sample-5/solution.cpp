#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
char s[100];
int w[100],t=1,ok;
struct node{
    char c[3];
    int v;
}p[10000];
int getw(char *s){
    for(int i=1;i<=t;i++)if(strcmp(s,p[i].c)==0)return p[i].v;
    return -1;
}
int main(){
    while(1){
        scanf("%s",s);
        if(strcmp(s,"END_OF_FIRST_PART")==0)break;
        sscanf(s,"%s%d",p[++t].c,&w[t]);
    }
    while(1){
        scanf("%s",s);
        if(strcmp(s,"0")==0)break;
        int len=strlen(s),top=0;
        memset(w,0,sizeof(w));
        ok=1;
        for(int i=0;i<len;i++){
            if(isupper(s[i])){
                int k=1;
                if(i+1<len&&islower(s[i+1]))k=2,i++;
                p[++top].v=k;
                strncpy(p[top].c,s+i,k);
            }else if(isdigit(s[i])){
                int v=0;
                while(isdigit(s[i]))v=v*10+s[i++]-'0';
                p[top].v*=v;i--;
            }else if(s[i]=='('){
                p[++top].v=0;
                strcpy(p[top].c,"(");
            }else if(s[i]==')'){
                int j=top,k=0,v=0;
                while(j>0&&strcmp(p[j].c,"(")){
                    k+=p[j--].v;
                }
                while(isdigit(s[++i]))v=v*10+s[i]-'0';
                if(v==0)v=1;
                for(j=top;j>0&&strcmp(p[j].c,"(");j--)p[j].v*=v;
                top=j;p[top].v=k*v;strcpy(p[top].c,"");
            }
        }
        for(int i=1;i<=top;i++){
            int v=getw(p[i].c);
            if(v==-1){ok=0;break;}
            w[v]+=p[i].v;
        }
        if(ok){
            int ans=0;
            for(int i=1;i<=100;i++)ans+=w[i]*v[i];
            printf("%d\n",ans);
        }else printf("UNKNOWN\n");
    }
    return 0;
}
