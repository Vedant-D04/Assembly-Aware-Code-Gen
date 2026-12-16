#include <cstdio>
int main(){
    int H[10];
    for(int i=0;i<10;++i)scanf("%d",H+i);
    for(int i=0;i<3;++i){
        for(int j=i+1;j<10;++j)
            if(H[i]<H[j]){
                int t=H[i];
                H[i]=H[j];
                H[j]=t;
            }
        printf("%d\n",H[i]);
    }
}
