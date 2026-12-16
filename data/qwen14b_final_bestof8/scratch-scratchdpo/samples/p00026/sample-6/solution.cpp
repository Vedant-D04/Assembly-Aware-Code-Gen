#include<cstdio>
int main(){
    int n,m;
    int a[10][10]={0};
    scanf("%d,%d,%d",&n,&m,&a[n][m]);
    while(scanf("%d,%d,%d",&n,&m,&a[n][m])!=EOF);
    int max=0,zero=0;
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            switch(a[i][j]){
                case 1:a[i+1][j]++;
                        a[i-1][j]++;
                        a[i][j+1]++;
                        a[i][j-1]++;break;
                case 2:a[i+1][j]++;
                        a[i-1][j]++;
                        a[i][j+1]++;
                        a[i][j-1]++;
                        a[i+1][j+1]++;
                        a[i-1][j-1]++;
                        a[i+1][j-1]++;
                        a[i-1][j+1]++;break;
                case 3:a[i+1][j]++;
                        a[i-1][j]++;
                        a[i][j+1]++;
                        a[i][j-1]++;
                        a[i+1][j+1]++;
                        a[i-1][j-1]++;
                        a[i+1][j-1]++;
                        a[i-1][j+1]++;
                        a[i+2][j]++;
                        a[i-2][j]++;
                        a[i][j+2]++;
                        a[i][j-2]++;
                        a[i+2][j+2]++;
                        a[i-2][j-2]++;
                        a[i+2][j-2]++;
                        a[i-2][j+2]++;
                        a[i+2][j+1]++;
                        a[i-2][j-1]++;
                        a[i+2][j-1]++;
                        a[i-2][j+1]++;
                        a[i+1][j+2]++;
                        a[i-1][j-2]++;
                        a[i+1][j-2]++;
                        a[i-1][j+2]++;
                        break;
            }
        }
    }
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            if(max<a[i][j])max=a[i][j];
            if(a[i][j]==0)zero++;
        }
    }
    printf("%d\n%d",zero,max);
    return 0;
}
