#include<cstdio>
int p[105],cnt=0,tag=1,num=0;
char s[105];
long long n,m;
void dfs(int l,int r){
    int x=p[l],y=p[r];
    if(tag==1){
        num++;
        if(num>m)return ;
        if(x==l&&y==r){
            if(s[x]>='A'&&s[x]<='Z'){
                if(num==m){
                    printf("%c",s[x]);
                    tag=0;
                }
                return ;
            }
            else if(x+1==y){
                if(s[x+1]>='A'&&s[x+1]<='Z'){
                    n=s[x]-'0';
                    for(long long i=1;i<=n;i++){
                        if(tag==0)break;
                        dfs(x+1,x+1);
                    }
                }
            }
            else{
                n=0;
                for(int i=x;i<y;i++)n=n*10+s[i]-'0';
                for(long long i=1;i<=n;i++){
                    if(tag==0)break;
                    dfs(x+1,y-1);
                }
            }
        }
        else{
            dfs(x+1,y);
        }
    }
}
int main(){
    while(scanf("%s%lld",s,&m)!=EOF){
        if(s[0]==48&&m==0)break;
        cnt=0;
        for(int i=0;i<105;i++)p[i]=-1;
        for(int i=0;s[i]!=0;i++){
            if(s[i]=='(')p[cnt++]=i;
            else if(s[i]==')'){
                p[cnt++]=i;
                int j=cnt-2;
                while(p[j]>=0)j--;
                p[j]=p[cnt-1];
                cnt--;
            }
        }
        num=0;
        tag=1;
        dfs(0,cnt-1);
        if(tag==1)printf("0");
        printf("\n");
    }
    return 0;
}
