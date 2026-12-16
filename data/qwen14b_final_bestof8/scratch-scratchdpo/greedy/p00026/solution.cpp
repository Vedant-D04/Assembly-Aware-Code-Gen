#include<cstdio>
int a[10][10],b[10][10];
int main(){
	int x,y,z;
	while(scanf("%d,%d,%d",&x,&y,&z)!=EOF){
		for(int i=x-1;i<=x+1;i++){
			for(int j=y-1;j<=y+1;j++){
				if(i>=0&&i<10&&j>=0&&j<10){
					a[i][j]++;
					b[i][j]=1;
				}
			}
		}
		if(z==2){
			for(int i=x-2;i<=x+2;i++){
				for(int j=y-2;j<=y+2;j++){
					if(i>=0&&i<10&&j>=0&&j<10){
						a[i][j]++;
						b[i][j]=1;
					}
				}
			}
		}
		if(z==3){
			for(int i=x-3;i<=x+3;i++){
				for(int j=y-3;j<=y+3;j++){
					if(i>=0&&i<10&&j>=0&&j<10){
						a[i][j]++;
						b[i][j]=1;
					}
				}
			}
		}
	}
	int cnt=0,maxv=0;
	for(int i=0;i<10;i++){
		for(int j=0;j<10;j++){
			if(b[i][j]==0)cnt++;
			if(a[i][j]>maxv)maxv=a[i][j];
		}
	}
	printf("%d\n%d",cnt,maxv);
	return 0;
}
