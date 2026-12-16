#include <cstdio>
using namespace std;
int main(){
	int n;
	scanf("%d",&n);
	int a=n%10;
	n/=10;
	int b=n%10;
	n/=10;
	if(a==n) printf("Yes");
	else printf("No");
	return 0;
}
