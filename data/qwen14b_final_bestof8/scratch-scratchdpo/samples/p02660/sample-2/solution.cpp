#include<cstdio>
using namespace std;
long long n,m,ans;
int main(){
	scanf("%lld",&n);
	for(m=2;m*m<=n;m++)
		if(n%m==0){
			ans++;
			do{
				n/=m;
			}while(n%m==0);
		}
	if(n>1) ans++;
	printf("%lld",ans);
}
