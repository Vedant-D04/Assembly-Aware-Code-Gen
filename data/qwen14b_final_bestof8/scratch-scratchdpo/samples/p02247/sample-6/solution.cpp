#include<cstdio>
int main()
{
    char str[1005],pat[1005];
    scanf("%s%s",str,pat);
    int slen=strlen(str),plen=strlen(pat);
    for(int i=0;i<=slen-plen;i++)
    {
        int j;
        for(j=0;j<plen;j++)
            if(str[i+j]!=pat[j])
                break;
        if(j==plen) printf("%d\n",i);
    }
}
