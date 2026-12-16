#include<cstdio>
int n,a[100005],ans;
bool v[100005];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++){
		if(a[i]==i||v[i])continue;
		int j=i;
		while(!v[j]){
			v[j]=1;j=a[j];
		}
		ans++;
	}
	printf("%d",ans);
	return 0;
}
