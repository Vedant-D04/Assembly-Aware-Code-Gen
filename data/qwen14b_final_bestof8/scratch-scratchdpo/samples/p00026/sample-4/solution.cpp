#include<cstdio>
int g[10][10],n,m,cnt=0,maxd=0;
void f(int x,int y,int s){
    if(x<0||x>9||y<0||y>9)return;
    g[x][y]+=s;
    if(s==3){f(x-1,y,s-1);f(x+1,y,s-1);f(x,y-1,s-1);f(x,y+1,s-1);}
    if(s==2){f(x-1,y,s-1);f(x+1,y,s-1);f(x,y-1,s-1);f(x,y+1,s-1);}
    if(s==1){}
}
int main(){
    scanf("%d,%d,%d",&n,&m,&c);
    while(n>=0&&m>=0&&c>=0){
        f(n,m,c);
        scanf("%d,%d,%d",&n,&m,&c);
    }
    for(int i=0;i<10;i++)
        for(int j=0;j<10;j++){
            if(g[i][j]==0)cnt++;
            maxd=max(maxd,g[i][j]);
        }
    printf("%d\n%d",cnt,maxd);
}
