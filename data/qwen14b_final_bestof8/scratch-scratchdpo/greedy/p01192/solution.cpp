#include<cstdio>
int n,c[55],f[1005];
int main(){
	int T=0;
	while(scanf("%d",&n)&&n){
		for(int i=1;i<=n;i++)scanf("%d",&c[i]);
		for(int i=1;i<=1000;i++)f[i]=1005;
		f[0]=0;
		for(int i=1;i<=n;i++)
			for(int j=c[i];j<=1000;j++)
				f[j]=f[j-c[i]]+1;
		bool flag1=true,flag2=true;
		for(int i=1;i<=1000;i++){
			if(f[i]==1005){flag1=false;break;}
			int t=i;
			int cnt=0;
			for(int j=n;j>=1;j--){
				cnt+=t/c[j];
				t%=c[j];
			}
			if(cnt!=f[i]){flag2=false;break;}
		}
		printf("Case #%d: ",++T);
		if(!flag1)printf("Cannot pay some amount\n");
		else if(!flag2)printf("Cannot use greedy algorithm\n");
		else printf("OK\n");
	}
	return 0;
}
