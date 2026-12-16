#include <stdio.h>

int main(){
	char s[105];
	int cnt=0;
	scanf("%s",s);
	for(int i=0;i<strlen(s)/2;i++){
		if(s[i]!=s[strlen(s)-i-1])cnt++;
	}
	printf("%d",cnt);
	return 0;
}
