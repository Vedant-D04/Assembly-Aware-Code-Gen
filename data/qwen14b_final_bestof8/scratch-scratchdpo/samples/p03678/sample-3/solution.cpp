#include<cstdio>
char s[200010],c;
int n,l,r,i,j,t,f[26],p;
int main(){
	scanf("%s",s);
	n=strlen(s);
	for(i=0;i<n;++i)
		++f[s[i]-'a'];
	for(i=0;i<n;++i){
		t=(i+j)%n;
		c=s[t];
		if(c=='a')printf("1 ");
		else printf("0 ");
	}
	return 0;
}
