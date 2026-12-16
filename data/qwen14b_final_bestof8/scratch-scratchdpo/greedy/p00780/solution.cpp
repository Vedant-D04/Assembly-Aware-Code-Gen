#include<cstdio>
using namespace std;
int main(){
	int n;
	while(scanf("%d",&n),n){
		int ans=0;
		for(int i=2;i<=n/2;i++){
			bool flag=true;
			for(int j=2;j*j<=i;j++)if(i%j==0){flag=false;break;}
			if(!flag)continue;
			int t=n-i;
			for(int j=2;j*j<=t;j++)if(t%j==0){flag=false;break;}
			if(flag)ans++;
		}
		printf("%d\n",ans);
	}
	return 0;
}
