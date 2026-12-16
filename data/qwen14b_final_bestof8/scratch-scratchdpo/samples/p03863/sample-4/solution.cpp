#include<cstdio>
char s[100005];
int main(){
	scanf("%s",s+1);
	int n=strlen(s+1),k=1;
	for(int i=2;i<=n;++i)
		if(s[i]!=s[i-1]) k^=1;
	printf("%s\n",k?"First":"Second");
	return 0;
}
