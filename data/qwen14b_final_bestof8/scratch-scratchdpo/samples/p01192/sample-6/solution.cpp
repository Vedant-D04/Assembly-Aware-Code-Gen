#include<cstdio>
#include<algorithm>
using namespace std;
int main(){
	int i,j,k,n,c[55],ca=0;
	while(scanf("%d",&n)&&n){
		ca++;
		for(i=1;i<=n;i++)scanf("%d",c+i);
		bool flag=false;
		for(i=1;i<=1000;i++){
			k=i; j=0;
			for(;j<=n&&k>0;j++)k-=c[n-j];
			if(k!=0){flag=true;break;}
		}
		if(flag){printf("Case #%d: Cannot pay some amount\n",ca);continue;}
		for(i=1;i<=1000;i++){
			k=i;j=n;int t=0;
			while(j>=1&&k>0){
				t+=k/c[j];k%=c[j];
				j--;
			}
			if(t!=1){printf("Case #%d: Cannot use greedy algorithm\n",ca);flag=true;break;}
		}
		if(!flag)printf("Case #%d: OK\n",ca);
	}
	return 0;
}
