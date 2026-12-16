#include <cstdio>
int main(){
    int heights[10];
    for(int i=0;i<10;i++){
        scanf("%d",heights+i);
    }
    for(int i=0;i<3;i++){
        int maxIndex=i;
        for(int j=i+1;j<10;j++){
            if(heights[j]>heights[maxIndex]){
                maxIndex=j;
            }
        }
        int temp=heights[i];
        heights[i]=heights[maxIndex];
        heights[maxIndex]=temp;
    }
    printf("%d\n%d\n%d\n",heights[0],heights[1],heights[2]);
}
