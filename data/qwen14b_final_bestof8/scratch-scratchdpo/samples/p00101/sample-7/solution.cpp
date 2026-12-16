#include <cstdio>
char T[1005];
int main(){
	int N;
	scanf("%d",&N);
	while(N--){
		scanf(" %[^\n]",T);
		for(int i=0;i<strlen(T);i++){
			if(T[i]=='H' && T[i+1]=='o' && T[i+2]=='s' && T[i+3]=='h' && T[i+4]=='i' && T[i+5]=='n' && T[i+6]=='o'){
				printf("Hoshina");
				i+=6;
			}else{
				printf("%c",T[i]);
			}
		}
		printf("\n");
	}
	return 0;
}
