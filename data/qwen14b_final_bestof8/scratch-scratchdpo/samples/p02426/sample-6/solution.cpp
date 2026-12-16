#include<cstdio>
int n,m,k,q,a[10],b[64];
char c;
main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;i++){
        scanf("%d%d",&k,&a[i]);
        while(--k)scanf("%d",&b[a[i]]),a[i]|=1LL<<b[a[i]];
    }
    while(scanf(" %c%d ",&c,&k)!=EOF)
        if(c=='0')printf("%d\n",a[k]&(1LL<<k));
        else if(c=='1')a[k]|=a[m];
        else if(c=='2')a[k]&=~a[m];
        else if(c=='3')a[k]^=a[m];
        else if(c=='4')printf("%d\n",!(~a[k]&a[m]));
        else if(c=='5')printf("%d\n",!!(a[k]&a[m]));
        else if(c=='6')printf("%d\n",!a[k]&a[m]);
        else if(c=='7')printf("%d\n",__builtin_popcountll(a[k]&a[m]));
        else printf("%lld\n",a[k]&a[m]);
}
