#include <cstdio>
#include <algorithm>

int n,a[100005];
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
	}
	std::sort(a,a+n);
	int ans=a[n/2];
	int cnt=0;
	for(int i=0;i<n;i++){
		if(a[i]==ans)cnt++;
	}
	printf("%d",cnt);
	return 0;
}
