#include <cstdio>
#define maxn 100005
int n,a[maxn],res=0;
bool flag[maxn];
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        if(a[i]==i)flag[i]=1;
    }
    for(int i=1;i<=n;++i){
        if(flag[i])continue;
        int j=i;
        do{
            flag[j]=1;j=a[j];
        }while(j!=i);
        res++;
    }
    printf("%d",res-1);
}
