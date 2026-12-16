#include<cstdio>
int n,i,x;
char s[55];
int main(){
	scanf("%d%s",&n,s);
	for(i=0;i<n-2;i++)
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C')x++;
	printf("%d",x);
}
