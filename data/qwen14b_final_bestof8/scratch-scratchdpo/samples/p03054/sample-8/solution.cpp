#include <cstdio>
#include <cstring>
#define MAXN 200005
char S[MAXN],T[MAXN];
int main(){
    int H,W,N,sr,sc;
    scanf("%d%d%d%d%d",&H,&W,&N,&sr,&sc);
    scanf("%s%s",S,T);
    int dirx[]={0,-1,0,1},diry[]={-1,0,1,0};
    for(int i=0;i<N;i++){
        bool ok=false;
        for(int j=0;j<4;j++){
            char ch='L'+j;
            if(S[i]==ch||S[i]=='.'){
                int x=sr+dirx[j];
                int y=sc+diry[j];
                if(x>=1&&x<=H&&y>=1&&y<=W){
                    ok=true;
                    sr=x;
                    sc=y;
                    break;
                }
            }
        }
        if(!ok){
            puts("NO");
            return 0;
        }
        ok=false;
        for(int j=0;j<4;j++){
            char ch='L'+j;
            if(T[i]==ch||T[i]=='.'){
                int x=sr+dirx[j];
                int y=sc+diry[j];
                if(x>=1&&x<=H&&y>=1&&y<=W){
                    ok=true;
                    sr=x;
                    sc=y;
                    break;
                }
            }
        }
        if(!ok){
            puts("YES");
            return 0;
        }
    }
    puts("NO");
    return 0;
}
