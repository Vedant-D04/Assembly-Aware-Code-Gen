#include<cstdio>
using namespace std;
int n,m,a[100005],b[100005];
long long ans=1,mod=1000000007;
int main(){
	scanf("%d%s",&n,a);
	for(int i=0;i<n*2;i++) b[i]=a[i]=='B';
	for(int i=0;i<n*2;i++){
		if(b[i]){
			int j=i+1;
			while(j<n*2&&b[j]) j++;
			if(j==n*2){
				printf("0\n");
				return 0;
			}
			ans=ans*(j-i)%mod;
			for(int k=i;k<=j;k++) b[k]^=1;
		}
	}
	printf("%lld\n",ans);
	return 0;
}
