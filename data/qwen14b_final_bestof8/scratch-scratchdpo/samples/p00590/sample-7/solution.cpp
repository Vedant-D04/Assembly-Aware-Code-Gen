#include <stdio.h>
int a[10001],n,i,j,k;
int main()
{
    for(i=2;i<=10000;i++)
    {
        k=0;
        for(j=2;j<i;j++)
        {
            if(i%j==0)
            {
                k++;
            }
        }
        if(k==0)
        {
            a[i]=1;
        }
    }
    while(scanf("%d",&n)!=EOF)
    {
        i=1;
        j=n;
        k=0;
        while(i<j)
        {
            if(a[i]==1&&a[j]==1)
            {
                k++;
            }
            i++;
            j--;
        }
        printf("%d\n",k);
    }
}
