#include <cstdio>
int n,m,q,a[100010];
bool f[100010];
int main(){
	scanf("%d%d%d",&n,&m,&q);
	while(q--)scanf("%d",a+q);
	for(int i=q-1;i>=0;i--){
		if(f[a[i]]){puts("No");return 0;}
		f[a[i]]=1;
	}
	puts("Yes");
	return 0;
}
