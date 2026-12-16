#include <cstdio>
using namespace std;
int main(){
	int n,m=1000000000;
	scanf("%d",&n);
	for(int i=1;i*i<=n;i++){
		if(n%i==0){
			m=min(m,max(i,(n/i)));
		}
	}
	printf("%d",m);
	return 0;
}
