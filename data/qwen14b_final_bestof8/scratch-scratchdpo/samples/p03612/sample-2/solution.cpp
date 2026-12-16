#include <cstdio>
using namespace std;
int main(){
	int n;
	scanf("%d",&n);
	int ans=0;
	for(int i=1;i<=n;i++){
		int t;
		scanf("%d",&t);
		if(t==i)ans++;
	}
	printf("%d\n",max(0,n-ans-1));
}
