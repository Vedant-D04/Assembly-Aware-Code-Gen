#include<cstdio>
#define LL long long
int n,l,r;
char s[200010];
LL c[200010];
int main(){
    scanf("%s%d%d",s+1,&l,&r);
    n=strlen(s+1);
    for(int i=1;i<=n;++i)c[i]=c[i-1]+(s[i]==s[i+n/2]);
    if(l>=n/2+1){
        LL L=l-n/2,R=r-n/2;
        for(int i=0;i<26;++i)printf("%lld ",(LL)(R-L+1)*(c[n]-c[n/2])/(LL)n);
    }
    else if(r<=n/2){
        for(int i=0;i<26;++i)printf("0 ");
    }
    else{
        LL L=l,R=n/2;
        for(int i=0;i<26;++i)printf("%lld ",c[R]-c[L-1]);
        LL LL=1,L=1,R=r-n/2;
        for(int i=0;i<26;++i){
            printf("%lld ",((LL)(L-1)*c[n/2]+(R-L+1)*(c[n]-c[n/2]))/(LL)n);
        }
    }
}
