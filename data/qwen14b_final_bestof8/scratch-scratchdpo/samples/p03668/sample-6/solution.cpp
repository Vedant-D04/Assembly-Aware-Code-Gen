#include<cstdio>
int n,x,y,a[100005];
main(){
	scanf("%d",&n);
	while(n-1){
		scanf("%d%d",&x,&y);
		if(a[x]||a[y])--n;
		else a[x]=a[y]=1;
	}
	if(a[1])puts("Alice");
	else puts("Bob");
}
