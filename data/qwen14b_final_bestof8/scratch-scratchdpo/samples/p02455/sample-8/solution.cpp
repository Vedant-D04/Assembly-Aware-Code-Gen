#include<cstdio>
int s[1000001],n;
char c;
int main(){
	for(scanf("%d",&n);n--;){
		scanf(" %c%d",&c,&n);
		if(c=='0')printf("%d\n",++s[n]);
		else printf("%d\n",s[n]);
	}
}
