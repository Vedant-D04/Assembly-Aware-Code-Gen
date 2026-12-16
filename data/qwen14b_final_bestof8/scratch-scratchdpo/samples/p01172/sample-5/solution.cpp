#include<cstdio>
int a[1000005],b[1000005];
main()
{
    int i,j,x,y;
    while(scanf("%d%d",&x,&y),x||y)
    {
        memset(a,0,sizeof(a));
        memset(b,0,sizeof(b));
        j=0;
        while(x<y)
            x*=10,a[j++]=x/y,x%=y;
        for(i=0;i<j;i++)
            if(b[a[i]]==0)
                b[a[i]]=i+1;
            else
                break;
        printf("%d %d\n",b[a[i]]-1,j-b[a[i]]+1);
    }
}
