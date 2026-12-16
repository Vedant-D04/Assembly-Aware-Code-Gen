#include <stdio.h>
int main() {
	int n;
	scanf("%d", &n);
	int flag = 0;
	while(n) {
		if((n/1000 == (n/100)%10 && n/1000 == (n/10)%10) || 
		   ((n/100)%10 == (n/10)%10 && (n/100)%10 == n%10)) {
			flag = 1;
			break;
		}
		n /= 10;
	}
	if(flag)
		printf("Yes\n");
	else
		printf("No\n");
	return 0;
}
