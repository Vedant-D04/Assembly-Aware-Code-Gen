#include<cstdio>
int n,x,y,a[2000],f[2000][2];
int main(){
	scanf("%d%d%d",&n,&x,&y);
	for(int i=0;i<n;++i)scanf("%d",a+i);
	f[0][0]=a[0]-x;
	for(int i=1;i<n;++i){
		f[i][0]=f[i-1][1];
		int t=a[i]-y;
		for(int j=i-1;j>=0;--j){
			t=(t>(f[j][0]+a[i]-x)?t:(f[j][0]+a[i]-x));
		}
		f[i][1]=t;
	}
	printf("%d\n",f[n-1][1]);
	return 0;
}
