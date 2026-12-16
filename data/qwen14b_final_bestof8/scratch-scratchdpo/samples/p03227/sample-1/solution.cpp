#include<cstdio>
char s[4];
int main(){
	scanf("%s",s);
	int len=0;
	while(s[len])len++;
	if(len==2)printf("%s",s);
	else for(int i=len-1;i>=0;i--)printf("%c",s[i]);
	return 0;
}
