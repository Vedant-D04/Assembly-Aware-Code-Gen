#include <cstdio>
int main()
{
    int N,A,B;
    scanf("%d%d%d",&N,&A,&B);
    printf("%d\n",N*A<B?N*A:B);
    return 0;
}
