#include <stdio.h>
int main()
{
    int m[10], i, j;
    for(i=0;i<10;i++)
    {
        scanf("%d", &m[i]);
    }
    for(i=0;i<10;i++)
    {
        for(j=i+1;j<10;j++)
        {
            if(m[i]<m[j])
            {
                int temp=m[i];
                m[i]=m[j];
                m[j]=temp;
            }
        }
    }
    printf("%d\n%d\n%d\n", m[0], m[1], m[2]);
    return 0;
}
