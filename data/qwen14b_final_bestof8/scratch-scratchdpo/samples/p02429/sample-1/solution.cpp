#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,t,x[20],a[1<<20];
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<m;i++){
        scanf("%d",&x[i]);
        a[1<<x[i]]=1;
    }
    for(int i=1;i<(1<<n);i++)
        if(!a[i])for(int j=0;j<n;j++)if(i&(1<<j))a[i|=(1<<j)]=1;
    for(int i=0;i<(1<<n);i++)
        if(a[i]){
            printf("%d:",i);
            for(int j=0;j<n;j++)if(i&(1<<j))printf(" %d",j);
            puts("");
        }
}
