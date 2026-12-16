#include<cstdio>
int n,m,d[12],k,x;
char s[14];
int main(){
	for(;scanf("%d%s",&n,s),n||s[0];){
		k=0;for(x=0;s[x];x++)d[k++]=s[x]<='9'?s[x]-'0':s[x]-'A'+10;
		for(m=1;x--;m*=d[x]);
		for(x=0;m%N==0;x++,m/=n);
		printf("%d\n",x);
	}
}
