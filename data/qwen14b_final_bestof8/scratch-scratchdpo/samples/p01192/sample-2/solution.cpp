#include<cstdio>
int n,c[51],f[1001];
int main(){
	int T=0;
	while(scanf("%d",&n)&&n){
		for(int i=1;i<=n;i++)scanf("%d",c+i);
		for(int i=1;i<=1000;i++){
			f[i]=1001;
			for(int j=1;j<=n;j++)
				if(i>=c[j])
					f[i]=f[i-c[j]]+1;
		}
		bool flag1=true,flag2=false;
		for(int i=1;i<=1000;i++){
			if(f[i]==1001){flag1=false;break;}
			int t=i;
			for(int j=n;j>=1;j--){
				while(t>=c[j]){t-=c[j];}
			}
			if(t!=0)flag2=true;
		}
		printf("Case #%d: ",++T);
		if(!flag1)printf("Cannot pay some amount\n");
		else if(flag2)printf("Cannot use greedy algorithm\n");
		else printf("OK\n");
	}
	return 0;
}
