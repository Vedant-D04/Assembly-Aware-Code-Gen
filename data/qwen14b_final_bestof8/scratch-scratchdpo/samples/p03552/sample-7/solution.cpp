#include<cstdio>
int N,Z,W,a[2000],f[2000][2000],g[2000][2000];
int main(){
	scanf("%d%d%d",&N,&Z,&W);
	for(int i=0;i<N;++i)scanf("%d",a+i);
	for(int i=0;i<N;++i){
		f[i][i]=a[i]-W;
		g[i][i]=Z-a[i];
	}
	for(int len=2;len<=N;++len){
		for(int i=0;i+len-1<N;++i){
			int j=i+len-1;
			f[i][j]=f[i+1][j-1];
			g[i][j]=g[i+1][j-1];
			if(len&1){
				f[i][j]=max(f[i][j],g[i+1][j]-a[i]);
				f[i][j]=max(f[i][j],a[j]-g[i][j-1]);
				g[i][j]=min(g[i][j],f[i+1][j]+a[i]);
				g[i][j]=min(g[i][j],f[i][j-1]-a[j]);
			}else{
				f[i][j]=max(f[i][j],g[i][j-1]-a[j]);
				f[i][j]=max(f[i][j],a[i]-g[i+1][j]);
				g[i][j]=min(g[i][j],f[i][j-1]+a[j]);
				g[i][j]=min(g[i][j],f[i+1][j]-a[i]);
			}
		}
	}
	printf("%d\n",abs(f[0][N-1]));
	return 0;
}
