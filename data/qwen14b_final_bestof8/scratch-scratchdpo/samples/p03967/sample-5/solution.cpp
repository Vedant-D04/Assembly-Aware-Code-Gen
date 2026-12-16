#include <cstdio>
int n;
char c[100010];
int main(){
	scanf("%s",c+1);
	n=strlen(c+1);
	int ans=0,p=0;
	for(int i=1;i<=n;i++){
		if(c[i]=='p'){
			p++;
			ans-=p;
		}
		else ans+=p;
	}
	printf("%d\n",ans);
	return 0;
}
