#include<cstdio>
int n,m,a[100005],b[100005];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	int ans=0;
	for(int i=1,j=1;i<=n&&j<=m;){
		if(a[i]==b[j]){
			j++;
			ans++;
		}
		i++;
	}
	if(ans==m)printf("%d\n",ans);
	else printf("-1\n");
	return 0;
}
