#include<cstdio>
int main(){
	int n,x[1000],y[1000];
	scanf("%d",&n);
	for(int i=0;i<n;i++)scanf("%d",x+i);
	for(int i=0;i<n;i++){
		int t=-1,m=10000;
		for(int j=0;j<n;j++)if(x[j]<m&&x[j]>0){m=x[j];t=j;}
		y[i]=m;x[t]=-1;
	}
	int ans=0;
	for(int i=0;i<n-1;i++)ans+=y[i]+y[i+1];
	printf("%d\n",ans);
	return 0;
}
