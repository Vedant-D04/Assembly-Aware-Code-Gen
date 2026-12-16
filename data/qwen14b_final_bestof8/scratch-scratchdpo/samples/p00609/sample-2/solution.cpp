#include<cstdio>
using namespace std;
struct Point{
    double x,y;
}a[100000],b[100000];
int main(){
    int an,bn,R;
    while(scanf("%d%d%d",&an,&bn,&R)!=EOF){
        if(an==0&&bn==0) break;
        for(int i=0;i<an;i++){
            scanf("%lf%lf",&a[i].x,&a[i].y);
        }
        for(int i=0;i<bn;i++){
            scanf("%lf%lf",&b[i].x,&b[i].y);
        }
        int ans=0;
        for(int i=0;i<an;i++){
            int cnt=0;
            for(int j=0;j<bn;j++){
                double dx=a[i].x-b[j].x;
                double dy=a[i].y-b[j].y;
                if(dx*dx+dy*dy<=4*R*R) cnt++;
            }
            ans+=cnt;
        }
        printf("%d\n",ans);
    }
    return 0;
}
