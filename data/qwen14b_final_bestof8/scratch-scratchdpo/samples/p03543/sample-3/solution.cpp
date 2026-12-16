#include <stdio.h>
int main()
{
    int n;
    scanf("%d",&n);
    if(((n/1000)==((n/100)%10))||(((n/100)%10)==((n/10)%10))||(((n/10)%10)==(n%10)))
        printf("Yes");
    else
        printf("No");
    return 0;
}
