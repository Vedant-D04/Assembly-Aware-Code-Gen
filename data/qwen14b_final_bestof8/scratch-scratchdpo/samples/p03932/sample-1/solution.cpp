#include<cstdio>
int h,w,ma[205][205];
int main(){
	scanf("%d%d",&h,&w);
	for(int i=1;i<=h;++i)
		for(int j=1;j<=w;++j)
			scanf("%d",&ma[i][j]);
	for(int i=1;i<=h;++i)
		for(int j=1;j<=w;++j)
			ma[i][j]+=ma[i-1][j]+ma[i][j-1]-ma[i-1][j-1];
	printf("%d",ma[h][w]);
	return 0;
}
