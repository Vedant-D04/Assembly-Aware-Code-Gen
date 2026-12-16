#include<cstdio>
int main(){
	long long L,N;
	scanf("%lld%lld",&L,&N);
	long long X[N];
	for(int i=0;i<N;i++)scanf("%lld",&X[i]);
	long long ans=0;
	int p=0,d=1;
	while(N){
		if(p==0&&d==1){
			ans+=X[0];
			p=0;
			d=-1;
		}
		else if(p==N-1&&d==-1){
			ans+=(L-X[p]);
			p=N-1;
			d=1;
		}
		else{
			long long nx=p+d;
			if(d==1){
				ans+=(X[nx]-X[p]);
			}
			else{
				ans+=(L-X[p]+X[nx]);
			}
			p=nx;
		}
		N--;
	}
	printf("%lld\n",ans);
	return 0;
}
