#include <stdio.h>
int main(){
	char c;
	int x=0,y=0;
	while((c=getchar())!=EOF){
		if(c=='a')x++;
		else y++;
	}
	if(x>y)printf("First\n");
	else printf("Second\n");
}
