#include<stdio.h>
int f[20][20][20][20];
char s[37];
int main()
{
    int n;
    scanf("%d%s",&n,s);
    f[n-1][n-1][n][n]=1;
    for (int i=n-2;i>=0;i--)
        for (int j=i;j<=n-1;j++)
            for (int k=i+1;k<=n;k++)
                for (int l=k;l<=n;l++)
                    if (s[i]==s[l-1]) f[i][j][k][l]+=f[i+1][j][k-1][l];
                    else if (s[j]==s[k-1]) f[i][j][k][l]+=f[i][j-1][k][l-1];
                    else if (s[i]==s[k-1] && s[j]==s[l-1]) f[i][j][k][l]+=f[i+1][j-1][k-1][l];
    printf("%d",f[0][n-1][1][n]);
}
