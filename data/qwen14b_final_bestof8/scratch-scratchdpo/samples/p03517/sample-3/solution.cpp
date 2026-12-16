#include <cstdio>
#include <algorithm>

using namespace std;

#define MAX_N 100005
#define MAX_K 100005

int fa[MAX_K], N, M, K;
int ans, count;
struct node{
    int a, b, w;
}edge[MAX_N];

inline int read(){
    int f=1,x=0;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}

void init(int n){
    for(int i=1;i<=n;i++)fa[i]=i;
}

int find(int x){
    if(fa[x]==x)return x;
    else return fa[x]=find(fa[x]);
}

int main(){
    N=read();M=read();K=read();
    for(int i=1;i<=N;i++){
        int x=read();
        if(x)edge[++count].a=x;
    }
    for(int i=1;i<=N;i++){
        int x=read();
        if(x)edge[count].b=x;
    }
    for(int i=1;i<=M;i++){
        edge[i].w=read();
        edge[i].a=read();
        edge[i].b=read();
    }
    sort(edge+1,edge+M+1,[](const node &x,const node &y){return x.w<y.w;});
    init(K);
    for(int i=1;i<=M;i++){
        int fx=find(edge[i].a),fy=find(edge[i].b);
        if(fx==fy)continue;
        fa[fx]=fy;
        ans+=edge[i].w;
    }
    for(int i=1;i<=K;i++){
        if(find(i)!=find(1)){
            printf("-1\n");
            return 0;
        }
    }
    printf("%d\n",ans);
    return 0;
}
