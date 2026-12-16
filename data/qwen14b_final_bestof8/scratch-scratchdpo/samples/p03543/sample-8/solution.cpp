#include<stdio.h>
int main()
{
    int n;
    scanf("%d",&n);
    int a,b,c,d;
    a=n/1000;
    b=(n/100)%10;
    c=(n/10)%10;
    d=n%10;
    if(a==b && b==c || b==c && c==d)
    {
        printf("Yes");
    }
    else
    {
        printf("No");
    }
}
