#include <stdio.h>
#include <string.h>
#define MAX_S_LEN 100
char s[MAX_S_LEN + 1];

int main(){
	int len;
	int ret = 0;

	fgets(s, sizeof(s), stdin);
	len = strlen(s);
	if(len > 0 && s[len - 1] == '\n'){
		s[len - 1] = '\0';
		len--;
	}

	for(int i = 0; i < len / 2; i++){
		if(s[i] != s[len - i - 1]){
			ret++;
		}
	}
	printf("%d", ret);
	return 0;
}
