#include <cstdio>
#include <algorithm>
using namespace std;

int n,a[55],b[55],t;
bool f;

void dfs(int step,int sum){
	if(f)return;
	if(step==n){
		for(int i=0;i<n;i++)printf("%d ",b[i]);
		f=true;
		return;
	}
	for(int i=0;i<n;i++){
		if(a[i]){
			a[i]=0;
			if(step==0||sum%a[i]==0){
				b[step]=i+1;
				dfs(step+1,sum+a[i]);
			}
			a[i]=1;
		}
	}
}

int main(){
	while(scanf("%d",&n)&&n){
		int tot=0;
		for(int i=0;i<n;i++){
			scanf("%d",&a[i]);
			tot+=a[i];
		}
		f=false;
		dfs(0,0);
		if(!f)puts("No");
	}
	return 0;
}
