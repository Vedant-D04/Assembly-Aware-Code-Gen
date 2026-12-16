#include<cstdio>
int main(){
	int n,m;
	while(scanf("%d%d",&n,&m)!=EOF&&n){
		int sum1=0,sum2=0,a[110],b[110];
		for(int i=1;i<=n;++i)scanf("%d",a+i),sum1+=a[i];
		for(int i=1;i<=m;++i)scanf("%d",b+i),sum2+=b[i];
		int dif=sum1-sum2,flag=0;
		for(int i=1;i<=n;++i)for(int j=1;j<=m;++j)if(a[i]-b[j]==dif/2&&!(dif&1)){
				printf("%d %d\n",a[i],b[j]);
				flag=1;
				break;
			}
		if(!flag)printf("-1\n");
	}
	return 0;
}
