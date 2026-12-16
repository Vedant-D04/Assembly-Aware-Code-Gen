#include<stdio.h>
#include<algorithm>
using namespace std;
long long n,m,a,b,c,d,ans;
int main(){
	scanf("%lld%lld",&n,&m);
	for(int i=2;i<=min(n,m);i++){
		while(n%i==0&&m%i==0){
			n/=i;
			m/=i;
			a++;
		}
		if(a!=0){
			b++;
			a=0;
		}
	}
	ans+=b+1;
	if(ans==0)
		printf("1");
	else
		printf("%lld",ans);
	return 0;
}
