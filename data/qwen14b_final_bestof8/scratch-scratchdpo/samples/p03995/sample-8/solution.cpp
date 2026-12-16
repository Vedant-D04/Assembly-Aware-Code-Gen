#include <cstdio>
int main(){
    int R,C,N,a,b,c,d;
    scanf("%d%d%d",&R,&C,&N);
    for(int i=0;i<N;i++){
        scanf("%d%d%d",&a,&b,&c);
        if(a==1&&b==1)d=c;
        else if(a==1)d+=c-b;
        else if(b==1)d+=c-a;
        else d+=c-a-b;
        if(d<0||d>1e9)return !puts("No");
    }
    puts("Yes");
}
