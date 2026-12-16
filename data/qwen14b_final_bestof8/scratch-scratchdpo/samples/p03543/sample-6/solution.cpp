#include<cstdio>
int main(){
	int x;
	scanf("%d",&x);
	int t=x/1000;
	x%=1000;
	int h=x/100;
	x%=100;
	int s=x/10;
	int q=x%10;
	if(t==h&&h==s||h==s&&s==q) printf("Yes");
	else printf("No");
	return 0;
}
