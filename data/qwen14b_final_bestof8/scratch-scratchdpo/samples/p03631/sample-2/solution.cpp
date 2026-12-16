#include <cstdio>
int main(){
	int n;
	scanf("%d",&n);
	int rev = (n%10)*100 + ((n/10)%10)*10 + n/100;
	if(n == rev) printf("Yes");
	else printf("No");
	return 0;
}
