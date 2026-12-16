#include <stdio.h>

int main(){
	char s[11];
	scanf("%s",s);
	int len=0;
	int maxlen=0;
	for(int i=0;s[i]!='\0';i++){
		if(s[i]=='A' || s[i]=='C' || s[i]=='G' || s[i]=='T'){
			len++;
			maxlen=(maxlen>len)?maxlen:len;
		}
		else{
			len=0;
		}
	}
	printf("%d\n",maxlen);
	return 0;
}
