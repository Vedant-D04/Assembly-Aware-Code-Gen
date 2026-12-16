#include <cstdio>
using namespace std;
int n,a,b,c;
int main(){
scanf("%d",&n);
while(n--){
	scanf("%d%d%d",&a,&b,&c);
	if(a*a+b*b==c*c||a*a+c*c==b*b||b*b+c*c==a*a)
		printf("YES\n");
	else
		printf("NO\n");
}
return 0;
}
