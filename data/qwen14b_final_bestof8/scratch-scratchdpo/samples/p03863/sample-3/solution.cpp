#include<stdio.h>
int main(){
	int i,n;char a[100005];
	scanf("%s",a);
	n=strlen(a);
	if(n%2==0)printf("Second");
	else printf("First");
	return 0;
}
