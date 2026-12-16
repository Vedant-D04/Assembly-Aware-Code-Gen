#include <stdio.h>
#include <stdlib.h>

int main() {
    int n,m;
    while(scanf("%d %d",&n,&m) !=EOF && n!=0 && m!=0){
        int taro[n];
        int hanako[m];
        int sum_taro = 0;
        int sum_hanako = 0;
        for(int i = 0;i < n;i++){
            scanf("%d",&taro[i]);
            sum_taro += taro[i];
        }
        for(int i = 0;i < m;i++){
            scanf("%d",&hanako[i]);
            sum_hanako += hanako[i];
        }
        int min_sum = 10000000;
        int result_taro = -1;
        int result_hanako = -1;
        for(int i = 0;i < n;i++){
            for(int j = 0;j < m;j++){
                int new_sum_taro = sum_taro - taro[i] + hanako[j];
                int new_sum_hanako = sum_hanako - hanako[j] + taro[i];
                if(new_sum_taro == new_sum_hanako){
                    if(taro[i] + hanako[j] < min_sum){
                        min_sum = taro[i] + hanako[j];
                        result_taro = taro[i];
                        result_hanako = hanako[j];
                    }
                }
            }
        }
        if(result_taro == -1){
            printf("-1\n");
        }else{
            printf("%d %d\n",result_taro,result_hanako);
        }
    }
    return 0;
}
