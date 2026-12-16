#include<cstdio>
int n,m,q,a[100005],b[100005];
int main(){
	scanf("%d%d%d",&n,&m,&q);
	for(int i=1;i<=q;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)b[i]=0;
	for(int i=1;i<=q;i++)b[a[i]]++;
	int flag=1;
	for(int i=1;i<=m;i++)if(b[i]%n!=0){flag=0;break;}
	if(flag)printf("Yes\n");
	else printf("No\n");
	return 0;
}
