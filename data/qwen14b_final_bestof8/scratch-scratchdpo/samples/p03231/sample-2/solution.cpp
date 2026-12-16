#include<stdio.h>
#include<string.h>
int n,m,i,j,k,l,t;
char s[100005],t[100005];
int main(){
	scanf("%d%d%s%s",&n,&m,s,t);
	l=n*m/__gcd(n,m);
	for(i=0;i<n;i++){
		for(j=i;j<l;j+=n){
			if(s[i]!=t[j%m])goto llll;
		}
	}
	printf("%d\n",l);
	llll:printf("-1\n");
	return 0;
}
