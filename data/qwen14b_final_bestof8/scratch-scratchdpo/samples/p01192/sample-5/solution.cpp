#include<cstdio>
using namespace std;
int n,c[50],f[1001];
int main(){
	for(int kase=1;scanf("%d",&n)&&n;printf("Case #%d: ",kase++)){
		for(int i=0;i<n;i++)scanf("%d",c+i);
		for(int i=0;i<=1000;i++)f[i]=1e9;
		f[0]=0;
		for(int i=0;i<n;i++)
			for(int j=c[i];j<=1000;j++)
				f[j]=min(f[j],f[j-c[i]]+1);
		bool flag=true;
		for(int i=1;i<=1000;i++)
			if(f[i]==1e9){flag=false;break;}
		if(!flag){puts("Cannot pay some amount");continue;}
		for(int i=1;i<=1000;i++){
			int tmp=1e9;
			for(int j=n-1;j>=0;j--)
				if(i-c[j]>=0)tmp=min(tmp,f[i-c[j]]+1);
			if(tmp<f[i]){flag=false;break;}
		}
		if(!flag)puts("Cannot use greedy algorithm");
		else puts("OK");
	}
	return 0;
}
