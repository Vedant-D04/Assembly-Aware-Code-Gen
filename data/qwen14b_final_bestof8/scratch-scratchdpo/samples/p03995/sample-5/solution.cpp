#include<stdio.h>
int main()
{
    int r,c;
    scanf("%d%d",&r,&c);
    int n;
    scanf("%d",&n);
    int x,y;
    long long z;
    long long s[2][2];
    int f[2][2];
    for(int i=0;i<2;i++)
        for(int j=0;j<2;j++)
            s[i][j]=0,f[i][j]=0;
    while(n--)
    {
        scanf("%d%d%lld",&x,&y,&z);
        x--;
        y--;
        long long t=z-s[x&1][y&1];
        if(f[x&1][y&1]&&t!=s[x&1][y&1])
        {
            printf("No\n");
            return 0;
        }
        f[x&1][y&1]=1;
        for(int i=0;i<2;i++)
            for(int j=0;j<2;j++)
                s[(x+i)&1][(y+j)&1]+=t;
    }
    printf("Yes\n");
    return 0;
}
