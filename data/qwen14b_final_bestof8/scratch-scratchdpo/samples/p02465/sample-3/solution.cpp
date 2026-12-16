#include<stdio.h>
#define N 200005
int a[N],b[N];
int main(){
    int n,m,x,y,i;
    scanf("%d",&n);
    for(i=0;i<n;i++){
        scanf("%d",&x);
        a[x]=1;
    }
    scanf("%d",&m);
    for(i=0;i<m;i++){
        scanf("%d",&y);
        b[y]=1;
    }
    for(i=0;i<=1000000000;i++){
        if(a[i]==1 && b[i]==0){
            printf("%d\n",i);
        }
    }
}
