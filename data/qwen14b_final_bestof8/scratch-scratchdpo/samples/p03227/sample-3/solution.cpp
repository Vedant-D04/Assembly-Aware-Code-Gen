#include<stdio.h>
int main()
{
    char s[4];
    scanf("%s",s);
    int len=0;
    while(s[len]!='\0')
        len++;
    if(len==2)
        printf("%s",s);
    else
    {
        for(int i=len-1;i>=0;i--)
            printf("%c",s[i]);
    }
}
