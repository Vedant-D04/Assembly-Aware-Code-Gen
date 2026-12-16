#include<stdio.h>
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		char s[1001];
		scanf(" %[^\n]s",s);
		int len=strlen(s);
		for(int i=0;i<len;i++){
			if(!strncmp(&s[i],"Hoshino",7)){
				printf("Hoshina");
				i+=6;
			}else{
				printf("%c",s[i]);
			}
		}
		printf("\n");
	}
	return 0;
}
