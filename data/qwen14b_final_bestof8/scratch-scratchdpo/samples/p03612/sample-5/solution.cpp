#include <cstdio>
int n,a[100005],ans;
main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i)scanf("%d",&a[i]);
    for(int i=1;i<=n;++i)
        if(a[i]==i){
            int j=i+1;
            while(a[j]==j)++j;
            ans+=j-i;
            while(j>i)swap(a[j],a[j-1]),--j;
        }
    printf("%d\n",ans);
}
