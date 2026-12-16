#include <stdio.h>

int main() {
    int N;
    scanf("%d", &N);
    if(N/100 == N%10){
        printf("Yes");
    }else{
        printf("No");
    }
}
