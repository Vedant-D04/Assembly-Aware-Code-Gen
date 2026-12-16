#include<cstdio>
using namespace std;
int n,m,q;
int a[100005];
int main(){
	scanf("%d%d%d",&n,&m,&q);
	int t=0;
	for(int i=1;i<=q;i++){
		scanf("%d",&a[i]);
		if(a[i]==t+1) t++;
	}
	if(t==m) printf("Yes\n");
	else printf("No\n");
	return 0;
}
