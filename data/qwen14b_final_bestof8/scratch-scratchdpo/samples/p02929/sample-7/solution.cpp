#include<stdio.h>
#define MOD 1000000007
int main()
{
    int N,i,j,k,ans=1,t=0;
    char str[200010];
    scanf("%d",&N);
    scanf("%s",str);
    for(i=0;i<N*2;i++)
        if(str[i]=='B') t++;
    if(t%2!=0) 
    {
        printf("0");
        return 0;
    }
    k=t/2;
    for(i=N;i>0;i--)
    {
        ans=(long long)ans*i%MOD;
        k--;
        if(k>0)
            ans=(long long)ans*(i-1)%MOD;
    }
    printf("%d",ans);
    return 0;
}
