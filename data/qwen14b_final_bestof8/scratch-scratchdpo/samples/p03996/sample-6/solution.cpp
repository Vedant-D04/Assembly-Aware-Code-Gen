#include<cstdio>
int n,m,q,a;
bool f[100005];
int main(){
	scanf("%d%d%d",&n,&m,&q);
	while(q--){
		scanf("%d",&a);
		f[a]=true;
	}
	for(int i=1;i<=m;i++)
		if(!f[i]){
			puts("No");
			return 0;
		}
	puts("Yes");
	return 0;
}
