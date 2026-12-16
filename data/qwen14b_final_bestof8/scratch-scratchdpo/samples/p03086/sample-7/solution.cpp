#include<stdio.h>
int main(){
	char s[11];
	scanf("%s",s);
	int ans=0;
	int n=0;
	for(int i=0;s[i];i++){
		if(s[i]=='A'||s[i]=='C'||s[i]=='G'||s[i]=='T'){
			n++;
			ans=ans>n?ans:n;
		}
		else{
			n=0;
		}
	}
	printf("%d\n",ans);
	return 0;
}
