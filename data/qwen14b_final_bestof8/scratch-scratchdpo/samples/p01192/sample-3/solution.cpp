#include<cstdio>
#define maxn 1005
int f[maxn],a[55],n;
int main(){
	int cas=0;
	while(scanf("%d",&n),n){
		cas++;
		f[0]=1;
		for(int i=1;i<=maxn;i++)f[i]=-1;
		for(int i=0;i<n;i++){
			scanf("%d",&a[i]);
			for(int j=a[i];j<=maxn;j++)
				if(f[j-a[i]]!=-1)
					f[j]=1;
		}
		bool flag=true;
		for(int i=1;i<=maxn;i++)
			if(f[i]==-1){
				flag=false;
				printf("Case #%d: Cannot pay some amount\n",cas);
				break;
			}
		if(flag){
			flag=false;
			for(int i=1;i<=maxn;i++)
				if(f[i]==1){
					int cnt=0;
					int x=i;
					for(int j=n-1;j>=0;j--){
						cnt+=(x/a[j]);
						x%=a[j];
					}
					int y=i;
					int cnt2=0;
					for(int j=0;j<n;j++){
						cnt2+=(y/a[j]);
						y%=a[j];
					}
					if(cnt!=cnt2){
						flag=true;
						printf("Case #%d: Cannot use greedy algorithm\n",cas);
						break;
					}
				}
			if(!flag)
				printf("Case #%d: OK\n",cas);
		}
	}
	return 0;
}
