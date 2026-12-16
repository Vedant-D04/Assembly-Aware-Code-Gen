#include<stdio.h>
int main(){
	char s[100];
	int i,j,n=0,l=0;
	scanf("%s",s);
	for(i=0;s[i];i++){
		for(j=i;s[j];j++){
			if(s[j]=='A'||s[j]=='C'||s[j]=='G'||s[j]=='T'){
				n++;
			}
			else{
				break;
			}
		}
		l=(n>l)?n:l;
		n=0;
	}
	printf("%d",l);
	return 0;
}
