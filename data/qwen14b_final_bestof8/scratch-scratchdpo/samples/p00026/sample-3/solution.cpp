#include <stdio.h>

int main()
{
    int map[10][10];
    int num=0,max=0;
    for(int i=0;i<10;i++)
    {
        for(int j=0;j<10;j++)
        {
            scanf("%d,%d,%d",&i,&j,&map[i][j]);
            if(map[i][j]==0)
                num++;
            if(map[i][j]>max)
                max=map[i][j];
        }
    }
    printf("%d\n%d",num,max);
    return 0;
}
