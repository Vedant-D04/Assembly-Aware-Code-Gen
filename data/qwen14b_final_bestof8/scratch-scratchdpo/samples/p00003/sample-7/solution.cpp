#include <cstdio>
using namespace std;
int t,x,y,z;
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d%d%d",&x,&y,&z);
		if(x*x+y*y==z*z||x*x+z*z==y*y||y*y+z*z==x*x)
			printf("YES\n");
		else printf("NO\n");
	}
	return 0;
}
