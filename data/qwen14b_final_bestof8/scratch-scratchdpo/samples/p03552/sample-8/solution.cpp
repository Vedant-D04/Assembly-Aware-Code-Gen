#include<cstdio>
int n,x,y;
long long a[2005];
int main(){
	scanf("%d%d%d",&n,&x,&y);
	for(int i=1;i<=n;i++)
		scanf("%lld",&a[i]);
	long long mx=-1e9,mi=1e9;
	for(int i=1;i<=n;i++){
		long long s=a[i]-y;
		if(s>mx){
			mx=s;
			int l=i,r=n;
			while(l<r){
				int mid=(l+r)>>1;
				if(a[mid]-x>=s)
					r=mid;
				else
					l=mid+1;
			}
			if(a[l]-x>=s)
				y=a[l];
		}
		s=x-a[i];
		if(s>mi){
			mi=s;
			int l=i,r=n;
			while(l<r){
				int mid=(l+r)>>1;
				if(a[mid]-y<=-s)
					r=mid;
				else
					l=mid+1;
			}
			if(a[l]-y<=-s)
				x=a[l];
		}
	}
	printf("%lld",x>y?x-y:y-x);
	return 0;
}
