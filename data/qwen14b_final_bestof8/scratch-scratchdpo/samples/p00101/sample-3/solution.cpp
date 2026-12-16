#include <cstdio>
#include <cstring>

char s[1005];

int main(){
	int T;
	scanf("%d\n",&T);
	while(T--){
		fgets(s,1005,stdin);
		char *p=strstr(s,"Hoshino");
		while(p){
			strcpy(p+6,p+7);
			p=strstr(s,"Hoshino");
		}
		printf("%s",s);
	}
}
