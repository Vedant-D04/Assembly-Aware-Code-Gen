#include<stdio.h>
int main(){
	char s[100];
	int i,j;
	int cnt=0;
	scanf("%s",s);
	for(i=0;s[i]!='\0';i++){
		j=i;
		while(s[j]!='\0'){
			if(s[i]!=s[j])cnt++;
			j++;
		}
	}
	printf("%d\n",cnt/2);
	return 0;
}
