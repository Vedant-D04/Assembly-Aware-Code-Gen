#include <cstdio>
int main() {
    int a[10][10]={0};
    int x,y,s;
    while (scanf("%d,%d,%d",&x,&y,&s)!=EOF){
        switch(s){
            case 1:
                if (x>=1&&x<=8&&y>=1&&y<=8) a[x-1][y-1]++;
                if (x>=0&&x<=9&&y>=1&&y<=8) a[x][y-1]++;
                if (x>=1&&x<=8&&y>=0&&y<=9) a[x-1][y]++;
                if (x>=0&&x<=9&&y>=0&&y<=9) a[x][y]++;
                break;
            case 2:
                if (x>=1&&x<=8&&y>=1&&y<=8) a[x-1][y-1]++;
                if (x>=0&&x<=9&&y>=1&&y<=8) a[x][y-1]++;
                if (x>=1&&x<=8&&y>=0&&y<=9) a[x-1][y]++;
                if (x>=0&&x<=9&&y>=0&&y<=9) a[x][y]++;
                if (x>=1&&x<=9&&y>=1&&y<=9) a[x][y]++;
                if (x>=0&&x<=8&&y>=1&&y<=9) a[x-1][y]++;
                if (x>=1&&x<=9&&y>=0&&y<=8) a[x][y-1]++;
                if (x>=0&&x<=8&&y>=0&&y<=8) a[x-1][y-1]++;
                break;
            case 3:
                for (int i=x-1;i<=x+1;i++)
                    for (int j=y-1;j<=y+1;j++)
                        if (i>=0&&i<=9&&j>=0&&j<=9) a[i][j]++;
                break;
        }
    }
    int cnt=0,maxn=0;
    for (int i=0;i<10;i++)
        for (int j=0;j<10;j++){
            if (a[i][j]==0) cnt++;
            if (a[i][j]>maxn) maxn=a[i][j];
        }
    printf("%d\n%d\n",cnt,maxn);
}
