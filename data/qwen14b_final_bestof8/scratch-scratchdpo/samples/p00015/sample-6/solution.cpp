#include<cstdio>
#include<algorithm>
#define MAX 200
using namespace std;
char s1[MAX],s2[MAX];
int a[MAX],b[MAX],c[MAX];
int len1,len2,len3;
void add()
{
    int i,j,k,carry=0;
    for(i=len1-1,j=len2-1,k=len3-1;i>=0 || j>=0;--i,--j,--k)
    {
        c[k] = carry + (i>=0?a[i]:0) + (j>=0?b[j]:0);
        carry = c[k]/10;
        c[k] %= 10;
    }
    if(carry)c[k--] = carry;
    len3 = len3 - k - 1;
}
int main()
{
    int T,i,j;
    scanf("%d",&T);
    while(T--)
    {
        scanf("%s%s",s1,s2);
        len1 = strlen(s1);
        len2 = strlen(s2);
        len3 = max(len1,len2)+1;
        memset(a,0,sizeof(a));
        memset(b,0,sizeof(b));
        memset(c,0,sizeof(c));
        for(i=0;i<len1;++i)a[len1-i-1] = s1[i] - '0';
        for(i=0;i<len2;++i)b[len2-i-1] = s2[i] - '0';
        add();
        if(len3>80)printf("overflow\n");
        else
        {
            for(i=0;i<len3;++i)printf("%d",c[i]);
            printf("\n");
        }
    }
    return 0;
}
