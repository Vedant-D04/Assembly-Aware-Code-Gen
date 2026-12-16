#include<cstdio>
#include<algorithm>
using namespace std;
char s[100010],t[100010];
int main(){
	int n,m,i,j,k;
	scanf("%d%d%s%s",&n,&m,s,t);
	for(k=1;k<=100000;k++)
		if(!(k%n)&&!(k%m)){
			i=k/n;j=k/m;
			for(int x=0;x<n;x++)if(s[x]!=s[i*x])goto nxt;
			for(int x=0;x<m;x++)if(t[x]!=t[j*x])goto nxt;
			printf("%d",k);
			return 0;
			nxt:;
		}
	printf("-1");
}
