#include<cstdio>
int n,v[22],c[22];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d%d",&v[i],&c[i]);
	int ans=-999999;
	for(int i=1;i<(1<<n);i++){
		int X=0,Y=0;
		for(int j=1;j<=n;j++)
			if(i&(1<<(j-1))){
				X+=v[j];
				Y+=c[j];
			}
		ans=(ans>(X-Y))?ans:(X-Y);
	}
	printf("%d",ans);
}
