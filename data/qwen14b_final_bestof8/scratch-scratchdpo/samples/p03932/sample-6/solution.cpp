#include <cstdio>
#include <algorithm>
using namespace std;
int h,w,a[200][200],f[200][200];
int main(){
	scanf("%d%d",&h,&w);
	for(int i=0;i<h;++i)
		for(int j=0;j<w;++j)
			scanf("%d",a[i]+j);
	f[0][0]=a[0][0];
	for(int i=0;i<h;++i){
		for(int j=0;j<w;++j){
			if(i>0)
				f[i][j]=max(f[i][j],f[i-1][j]);
			if(j>0)
				f[i][j]=max(f[i][j],f[i][j-1]);
			if(i<h-1)
				f[i+1][j]=max(f[i+1][j],f[i][j]+a[i+1][j]);
			if(j<w-1)
				f[i][j+1]=max(f[i][j+1],f[i][j]+a[i][j+1]);
		}
	}
	printf("%d\n",f[h-1][w-1]);
	return 0;
}
