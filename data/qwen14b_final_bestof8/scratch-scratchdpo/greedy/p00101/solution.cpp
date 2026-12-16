#include <cstdio>
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		char s[1005];
		scanf("%s",s);
		for(int i=0;s[i];i++){
			if(s[i]=='H'&&s[i+1]=='o'&&s[i+2]=='s'&&s[i+3]=='h'&&s[i+4]=='i'&&s[i+5]=='n'&&s[i+6]=='o'){
				printf("Hoshina");
				i+=6;
			}
			else printf("%c",s[i]);
		}
		printf("\n");
	}
	return 0;
}
