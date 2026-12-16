#include<cstdio>
int n,m,Q,flag=0,a[100005];
int main(){
	scanf("%d%d%d",&n,&m,&Q);
	for(int i=1;i<=Q;++i){
		scanf("%d",&a[i]);
		if(a[i]!=a[i-1]) flag=!flag;
	}
	if(flag) printf("No\n");
	else printf("Yes\n");
	return 0;
}
