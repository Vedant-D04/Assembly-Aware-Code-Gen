#include<cstdio>
int main(){
	char s[12];
	int len=0,maxlen=0;
	scanf("%s",s);
	for(int i=0;s[i];i++){
		if(s[i]=='A'||s[i]=='C'||s[i]=='G'||s[i]=='T'){
			len++;
			if(len>maxlen)
				maxlen=len;
		}
		else
			len=0;
	}
	printf("%d",maxlen);
	return 0;
}
