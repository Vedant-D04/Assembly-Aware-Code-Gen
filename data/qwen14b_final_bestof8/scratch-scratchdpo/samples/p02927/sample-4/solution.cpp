#include <cstdio>
int main()
{
    int M,D;scanf("%d%d",&M,&D);
    int ans=0;
    for(int i=2;i<=9;++i)
        for(int j=2;j<=9;++j)
            if(i*j<=M&&i*10+j<=D)++ans;
    printf("%d",ans);
}
