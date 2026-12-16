#include<cstdio>
int n,m,p,a[2005],b[2005];
int main(){
    scanf("%d%d%d",&n,&m,&p);
    for(int i=1;i<=n;++i)scanf("%d",&a[i]);
    if(n&1)a[++n]=0;
    for(int i=n-1;i>=1;i-=2)a[i]=a[i+1]-a[i];
    for(int i=1;i<=n;++i)b[i]=b[i-1]+a[i];
    int ans=(m-p)>0?m-p:p-m;
    for(int i=1;i<n;++i){
        int t=b[i];
        if(t>p&&t<m)ans=(m-t)>0?(m-t):t-m;
        else if(t>m&&t<p)ans=(t-p)>0?t-p:(p-t);
    }
    printf("%d\n",ans);
}
