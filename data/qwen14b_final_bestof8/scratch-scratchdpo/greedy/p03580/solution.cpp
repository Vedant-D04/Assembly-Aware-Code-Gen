#include<cstdio>
int n,a,b,c,d;
char s[500001];
int main(){
	scanf("%d%s",&n,s+1);
	for(int i=1;i<=n;++i){
		a+=s[i]=='1';
		b+=a==2;
		c+=b==2;
		d+=c==2;
	}
	printf("%d",d);
	return 0;
}
