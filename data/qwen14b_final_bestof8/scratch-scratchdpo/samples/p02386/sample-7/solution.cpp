#include <cstdio>
int n,x[100][6];
int main()
{
    scanf("%d",&n);
    for(int i=0;i<n;++i)
        for(int j=0;j<6;++j)
            scanf("%d",&x[i][j]);
    for(int i=0;i<n;++i)
        for(int j=i+1;j<n;++j)
        {
            int t=0;
            for(int k=0;k<6;++k)
                if(x[i][k]==x[j][(k+1)%6]||x[i][k]==x[j][(k+2)%6]||
                   x[i][k]==x[j][(k+3)%6]||x[i][k]==x[j][(k+4)%6]||
                   x[i][k]==x[j][(k+5)%6])
                    ++t;
            if(t==6)
            {
                printf("No");
                return 0;
            }
        }
    printf("Yes");
    return 0;
}
