#include<cstdio>
using namespace std;
int a[100001],b[100001],n,m,q,x,l,r,mid;
int main(){
	scanf("%d%d%d",&n,&m,&q);
	for(int i=0;i<q;i++){
		scanf("%d",&x);
		a[x]++;
	}
	l=0;r=m+1;
	while(l+1!=r){
		mid=(l+r)>>1;
		int cnt=0;
		for(int i=1;i<=m;i++){
			cnt+=(a[i]+mid-1)/mid;
		}
		if(cnt<=n)r=mid;else l=mid;
	}
	x=a[1]/r+(a[1]%r!=0);
	for(int i=2;i<=m;i++){
		if(a[i]/r+(a[i]%r!=0)!=x){printf("No\n");return 0;}
	}
	printf("Yes\n");
	return 0;
}
