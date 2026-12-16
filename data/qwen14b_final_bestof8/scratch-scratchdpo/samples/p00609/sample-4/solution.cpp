#include <cstdio>
#define maxn 100000+10
#define INF 1e9
int n,m,R;
double ans;
struct point{
    int x,y;
    bool operator<(const point &b)const{
        return x<b.x;
    }
}a[maxn],b[maxn];
int main(){
    while(scanf("%d%d%d",&n,&m,&R)!=EOF){
        if(n==0&&m==0)break;
        for(int i=1;i<=n;i++)scanf("%d%d",&a[i].x,&a[i].y);
        for(int i=1;i<=m;i++)scanf("%d%d",&b[i].x,&b[i].y);
        ans=0;
        for(int i=1;i<=n;i++){
            int cnt=0;
            for(int j=1;j<=m;j++){
                int d=(a[i].x-b[j].x)*(a[i].x-b[j].x)+(a[i].y-b[j].y)*(a[i].y-b[j].y);
                if(d<=(2*R)*(2*R))cnt++;
            }
            ans+=cnt;
        }
        printf("%.0f\n",ans);
    }
    return 0;
}
