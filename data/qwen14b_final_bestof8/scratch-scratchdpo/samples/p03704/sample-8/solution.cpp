#include<cstdio>
int d,n,t;
int main(){
    scanf("%d",&d);
    for(int i=1;i<=10;++i){
        t=d;
        while(t>=9)++i,t/=10;
        if(i==10)break;
        n=0;
        for(int j=i-1;j>=0;--j){
            n*=10;
            n+=t%10;
            t/=10;
        }
        if(n-d>0&&n-d==rev(n))++i;
    }
    printf("%d\n",i-1);
    return 0;
}
