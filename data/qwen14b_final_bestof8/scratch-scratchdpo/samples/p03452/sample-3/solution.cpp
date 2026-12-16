#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;

const int MAXN=100000+5;
int n,m,L[MAXN],R[MAXN],D[MAXN],fa[MAXN];

int find(int x){
    return x==fa[x]?x:fa[x]=find(fa[x]);
}

int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        scanf("%d%d%d",&L[i],&R[i],&D[i]);
        int a=find(L[i]),b=find(R[i]);
        if(a==b && D[i]!=0){
            printf("No\n");
            return 0;
        }
        if(a!=b) fa[a]=b;
    }
    printf("Yes\n");
    return 0;
}
