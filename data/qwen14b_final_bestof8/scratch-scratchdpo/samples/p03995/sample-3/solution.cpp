#include <stdio.h>

int main(){
    int R,C,N;
    scanf("%d %d %d",&R,&C,&N);
    int a[N],b[N];
    int i,j;
    for(i=0;i<N;i++){
        scanf("%d %d %d",&a[i],&b[i],&j);
        a[i]--;
        b[i]--;
    }
    int flag=1;
    for(i=0;i<N-1;i++){
        if(a[i]==a[i+1]){
            if(b[i]!=b[i+1] && (j+i)%2==1){
                flag=0;
                break;
            }
        }else if(b[i]==b[i+1]){
            if(a[i]!=a[i+1] && (j+i)%2==1){
                flag=0;
                break;
            }
        }else{
            if((j+i)%2!=((a[i+1]-a[i])+(b[i+1]-b[i]))%2){
                flag=0;
                break;
            }
        }
    }
    if(flag==1){
        printf("Yes");
    }else{
        printf("No");
    }
}
