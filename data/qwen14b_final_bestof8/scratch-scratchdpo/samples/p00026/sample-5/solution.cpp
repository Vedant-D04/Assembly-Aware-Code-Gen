#include <cstdio>
int main(){
	int a[10][10]={0};
	int n=0;
	int x,y,s;
	while(scanf("%d,%d,%d",&x,&y,&s)!=EOF){
		a[x][y]++;
		if(s>=1){
			if(x+1<10)a[x+1][y]++;
			if(x-1>=0)a[x-1][y]++;
		}
		if(s>=2){
			if(y+1<10)a[x][y+1]++;
			if(y-1>=0)a[x][y-1]++;
		}
		if(s==3){
			if(x+1<10&&y+1<10)a[x+1][y+1]++;
			if(x+1<10&&y-1>=0)a[x+1][y-1]++;
			if(x-1>=0&&y+1<10)a[x-1][y+1]++;
			if(x-1>=0&&y-1>=0)a[x-1][y-1]++;
		}
	}
	int cnt=0,maxv=0;
	for(int i=0;i<10;i++){
		for(int j=0;j<10;j++){
			if(a[i][j]==0)cnt++;
			if(a[i][j]>maxv)maxv=a[i][j];
		}
	}
	printf("%d\n%d",cnt,maxv);
	return 0;
}
