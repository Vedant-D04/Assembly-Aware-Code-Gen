#include<cstdio>
using namespace std;
int n,a[100005],b[100005],ans,l,r,mid;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++){
		l=1;r=n;
		while(l<r){
			mid=(l+r)/2;
			int s=0;
			for(int j=i;j<=n;j++){
				if(a[j]<=a[mid])s++;
			}
			if(s>=i+mid-n)b[mid]=1;
			if(s<i+mid-n)r=mid;
			else l=mid+1;
		}
		b[l]=1;
	}
	l=1;r=n;
	while(l<r){
		mid=(l+r)/2;
		int s=0;
		for(int i=1;i<=n;i++)if(b[i]<=b[mid])s++;
		if(s>=n/2+1)ans=b[mid];
		if(s>n/2+1)r=mid;
		else l=mid+1;
	}
	printf("%d\n",ans);
	return 0;
}
