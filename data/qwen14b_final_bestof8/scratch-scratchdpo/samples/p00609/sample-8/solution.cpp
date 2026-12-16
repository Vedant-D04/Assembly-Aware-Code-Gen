#include<cstdio>
using namespace std;
int N,M,R,x,y,dx,dy;
int main(){
	while(scanf("%d%d%d",&N,&M,&R),N+M){
		long long ans=0;
		int p[N],q[M];
		for(int i=0;i<N;++i)scanf("%d%d",&p[i],&q[i]);
		for(int i=0;i<M;++i){
			scanf("%d%d",&x,&y);
			for(int j=0;j<N;++j){
				dx=x-p[j];dy=y-q[j];
				if(dx*dx+dy*dy<=4*R*R)++ans;
			}
		}
		printf("%lld\n",ans);
	}
	return 0;
}
