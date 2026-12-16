#include<stdio.h>
int main(){
    int N,p[10],max=0,max_i=0;
    scanf("%d",&N);
    for(int i=0;i<N;i++){
        scanf("%d",&p[i]);
        if(p[i]>max){
            max=p[i];
            max_i=i;
        }
    }
    int sum=0;
    for(int i=0;i<N;i++){
        if(i!=max_i){
            sum+=p[i];
        }else{
            sum+=p[i]/2;
        }
    }
    printf("%d",sum);
}
