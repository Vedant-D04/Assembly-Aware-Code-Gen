#include <cstdio>
using namespace std;
int main(){
	int n,a,b;
	scanf("%d%d%d",&n,&a,&b);
	int ans=a*n;
	if(ans>b)ans=b;
	printf("%d\n",ans);
}
