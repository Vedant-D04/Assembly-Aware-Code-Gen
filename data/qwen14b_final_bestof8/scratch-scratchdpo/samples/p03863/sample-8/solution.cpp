#include<cstdio>
int n,x;
char c[100005];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf(" %c",&c[i]);
	x=0;
	for(int i=2;i<n;i++){
		if(c[i-1]!=c[i]&&c[i+1]!=c[i])x++;
	}
	if(x&1)printf("First\n");
	else printf("Second\n");
}
