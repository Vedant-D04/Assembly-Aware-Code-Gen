#include <stdio.h>
int main(){
    int N,A,B;
    scanf("%d %d %d",&N,&A,&B);
    int plan1=N*A;
    if(plan1<B)
        printf("%d\n",plan1);
    else
        printf("%d\n",B);
    return 0;
}
