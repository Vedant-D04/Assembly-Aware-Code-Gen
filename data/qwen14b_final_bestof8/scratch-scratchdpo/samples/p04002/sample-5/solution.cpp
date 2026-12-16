#include<cstdio>
using namespace std;
int ans[10];
int main()
{
    int H,W,N;
    scanf("%d%d%d",&H,&W,&N);
    if(N==0){
        ans[0]=1LL*(H-2)*(W-2);
        for(int i=1;i<10;i++)
            printf("%d\n",ans[i]);
        return 0;
    }
    int x,y;
    int l=0,r=0;
    int f[N*2][2],c[10];
    f[l][0]=1,f[l++][1]=-1;
    for(int i=1;i<=N;i++){
        scanf("%d%d",&x,&y);
        f[l][0]=x,f[l++][1]=y;
        f[l][0]=x,f[l++][1]=-y;
    }
    f[l][0]=1<<30,f[l++][1]=1<<30;
    for(int i=0;i<l;i++){
        memset(c,0,sizeof(c));
        int st=0;
        for(int j=i+1;j<l;j++){
            int t=(f[j][0]-f[i][0])*(f[j][1]-f[i][1]);
            if(t==9)
                c[9]++;
            else if(t>0&&t<9){
                int k=(f[j][0]+f[i][0])/2-(f[j][1]+f[i][1])/2;
                int d=(f[j][0]-f[i][0])-(f[j][1]-f[i][1]);
                if(k>=0&&k<=1&&d>=0&&d<=1)
                    c[t]++;
            }
        }
        for(int j=0;j<10;j++)
            ans[j]+=c[j];
    }
    for(int i=0;i<10;i++)
        printf("%d\n",ans[i]);
    return 0;
}
