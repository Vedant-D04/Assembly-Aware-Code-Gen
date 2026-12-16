#include<stdio.h>
int main(){
	char str[100];
	scanf("%s",str);
	int len=0;
	while(str[len]!='\0')
		len++;
	int count=0;
	for(int i=0;i<len/2;i++){
		if(str[i]!=str[len-i-1])
			count++;
	}
	printf("%d\n",count);
	return 0;
}
