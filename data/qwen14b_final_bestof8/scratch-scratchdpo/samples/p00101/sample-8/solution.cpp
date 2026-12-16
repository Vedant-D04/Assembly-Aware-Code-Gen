#include <cstdio>
char s[1001];
int main(){
	int T;scanf("%d\n",&T);
	while(T--){
		fgets(s,1001,stdin);
		for(int i=0;s[i];i++){
			if(!strncmp(s+i,"Hoshino",7)){
				printf("Hoshina");
				i+=6;
			}
			else printf("%c",s[i]);
		}
	}
	return 0;
}
