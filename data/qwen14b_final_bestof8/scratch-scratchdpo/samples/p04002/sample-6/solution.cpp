```cpp
#include<cstdio>
#define LL long long
const int M=10;
int h,w,n;
int a[M][M];
int f[1<<M],g[1<<M];
int main(){
    scanf("%d%d%d",&h,&w,&n);
    for(int i=0;i<n;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        x--;y--;
        a[x][y]=1;
    }
    for(int i=0;i<h;i++){
        for(int j=0;j<(1<<w);j++)f[j]=0;
        for(int j=0;j<w;j++){
            int s=0;
            for(int k=0;k<3;k++){
                if(i+k>=h)break;
                s=(s<<1)|a[i+k][j];
            }
            f[s]++;
        }
        for(int j=0;j<(1<<w);j++)g[j]=0;
        for(int j=0;j<w;j++){
            int s=0;
            for(int k=0;k<3;k++){
                if(j+k>=w)break;
                s=(s<<1)|(j+k<w?a[i][j+k]:0);
            }
            g[s]++;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=g[k&(1<<(w-l-1))];
            f[j]+=t;
        }
        for(int j=0;j<(1<<w);j++)for(int k=0;k<(1<<w);k++){
            int t=0;
            for(int l=0;l<3;l++)if((j>>l)&1)t+=f[k&(1<<(w-l-1))];
            g[j]+=
