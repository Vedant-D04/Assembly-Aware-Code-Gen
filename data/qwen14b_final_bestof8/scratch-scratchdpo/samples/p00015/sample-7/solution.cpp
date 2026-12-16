#include<cstdio>
int n,a[105],b[105],c[105],len;
int main()
{
    scanf("%d",&n);
    while(n--)
    {
        len=0;scanf("%s",a);scanf("%s",b);
        int l=strlen(a)-1,r=strlen(b)-1;
        while(l>=0||r>=0)
        {
            if(l>=0)c[len++]=a[l--]-'0';
            if(r>=0)c[len-1]+=b[r--]-'0';
        }
        for(int i=0;i<len-1;i++)
        {
            c[i+1]+=c[i]/10;c[i]%=10;
        }
        if(c[len]>0)len++;
        if(len>80)printf("overflow\n");
        else
        {
            for(int i=len-1;i>=0;i--)printf("%d",c[i]);
            printf("\n");
        }
    }
}
