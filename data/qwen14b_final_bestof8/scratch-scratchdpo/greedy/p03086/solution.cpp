#include<cstdio>
char s[11];
int main(){
	int n=0,m=0;
	scanf("%s",s);
	for(int i=0;s[i];i++){
		if(s[i]=='A'||s[i]=='C'||s[i]=='G'||s[i]=='T'){
			n++;
			m=m>n?m:n;
		}
		else n=0;
	}
	printf("%d\n",m);
	return 0;
}
