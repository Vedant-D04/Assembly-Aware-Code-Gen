#include<cstdio>
int main(){
	int n;
	while(scanf("%d",&n)&&n){
		int ans=0;
		for(int i=0;i*i*i<=n;i++){
			int t=n-i*i*i;
			int l=0,r=1000;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(mid*(mid+1)*(mid+2)/6>t)r=mid-1;
				else l=mid;
			}
			ans=i*i*i+l*(l+1)*(l+2)/6;
		}
		printf("%d\n",ans);
	}
	return 0;
}
