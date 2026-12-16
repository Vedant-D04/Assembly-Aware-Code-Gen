#include <cstdio>
using namespace std;
int f[10][10],m=0,n=0;
int main(){
	for(int i=0;i<50;i++){
		int x,y,z;scanf("%d,%d,%d",&x,&y,&z);
		f[x][y]++;m=max(m,f[x][y]);
		if(z>=1)f[x-1][y-1]++,f[x-1][y],f[x-1][y+1]++;
		if(z>=2)f[x][y-1]++,f[x][y+1]++;
		if(z>=3)f[x+1][y-1]++,f[x+1][y],f[x+1][y+1]++;
	}
	for(int i=0;i<10;i++)for(int j=0;j<10;j++)if(f[i][j]==0)n++;
	printf("%d\n%d\n",n,m);
	return 0;
}
