#include <cstdio>
using namespace std;
int main(){
	int n,x;
	scanf("%d%d",&n,&x);
	int m[n];
	for(int i=0;i<n;i++){
		scanf("%d",&m[i]);
		x-=m[i];
	}
	int mi=1e9;
	for(int i=0;i<n;i++)mi=min(mi,m[i]);
	printf("%d\n",n+x/mi);
	return 0;
}
