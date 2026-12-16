#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,x,y,f,t,mp[100001],a[100001];
bool b[100001];
void find(int x){
	int l=0,r=0;
	a[l]=x;b[x]=true;
	while(l<=r){
		t=a[l];l++;
		for(int i=1;i<=n;i++){
			if(!b[i]&&mp[t*n+i]){
				a[++r]=i;b[i]=true;
			}
		}
	}
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;i++){
		scanf("%d%d",&x,&y);
		mp[x*n+y]=mp[y*n+x]=1;
	}
	find(1);
	if(a[f]==1){
		printf("-1\n");
	}else{
		while(a[f]!=1){
			f++;find(a[f]);
		}
		printf("%d\n",f);
	}
	return 0;
}
