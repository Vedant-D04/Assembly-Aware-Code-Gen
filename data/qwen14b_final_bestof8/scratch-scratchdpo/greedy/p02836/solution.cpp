#include<cstdio>
int main(){
	char s[105];
	int n,c=0;
	scanf("%s",s);
	n=strlen(s);
	for(int i=0;i<n/2;i++)
		if(s[i]!=s[n-i-1])c++;
	printf("%d\n",c);
	return 0;
}
