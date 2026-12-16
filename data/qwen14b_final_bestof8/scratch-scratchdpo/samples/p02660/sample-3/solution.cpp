#include<cstdio>
using namespace std;
typedef long long ll;
ll n,i,j,k,t,x;
int main(){
	scanf("%lld",&n);
	if(n==1){puts("0");return 0;}
	t=0;
	for(i=2;i*i<=n;i++){
		if(n%i==0){
			x=n;
			j=0;
			while(x%i==0){
				j++;
				x/=i;
			}
			t++;
		}
		n=x;
	}
	if(n>1)t++;
	printf("%lld\n",t);
	return 0;
}
