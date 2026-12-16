#include<cstdio>
#include<cstring>
int main(){
    int n,m,q,a,b,aa[64],bb[64],cc[10];
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        cc[i]=0;
        scanf("%d",&m);
        for(int j=0;j<m;++j){
            scanf("%d",&a);
            aa[a]=1;
        }
        for(int j=0;j<64;++j){
            cc[i]=cc[i]*2+aa[j];
            aa[j]=0;
        }
    }
    scanf("%d",&q);
    while(q--){
        scanf("%d%d",&a,&b);
        switch(a){
            case 0:
                printf("%d\n",((cc[b]>>a)&1));
                break;
            case 1:
                cc[b]|=cc[a];
                break;
            case 2:
                cc[b]&=~cc[a];
                break;
            case 3:
                cc[b]^=cc[a];
                break;
            case 4:
                printf("%d\n",(((~cc[b])|cc[a])==0));
                break;
            case 5:
                printf("%d\n",(((cc[b])&cc[a])!=0));
                break;
            case 6:
                printf("%d\n",(((cc[b])&cc[a])==0));
                break;
            case 7:
                printf("%d\n",__builtin_popcountll(cc[b]&cc[a]));
                break;
            case 8:
                printf("%llu\n",cc[b]&cc[a]);
                break;
        }
    }
}
