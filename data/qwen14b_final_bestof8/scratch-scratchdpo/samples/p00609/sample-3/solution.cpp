#include <cstdio>
#include <algorithm>

struct Point {
	int x, y;
};

int AN, BN, R;
Point PA[100005], PB[100005];
long long ans;

int main(){
	while(1){
		scanf("%d%d%d", &AN, &BN, &R);
		if(AN==0 && BN==0)
			break;
		for(int i=0; i<AN; i++){
			scanf("%d%d", &PA[i].x, &PA[i].y);
		}
		for(int i=0; i<BN; i++){
			scanf("%d%d", &PB[i].x, &PB[i].y);
		}
		ans=0;
		std::sort(PA, PA+AN);
		std::sort(PB, PB+BN);
		for(int i=0, j=0; i<AN; i++){
			int cnt=0;
			while(j<BN && PB[j].x-PA[i].x<=2*R){
				cnt++;
				j++;
			}
			int l=j, r=BN-1;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(PB[mid].x-PA[i].x<=2*R)
					l=mid;
				else
					r=mid-1;
			}
			for(int k=j-1; k<=l; k++){
				if((PA[i].x-PB[k].x)*(PA[i].x-PB[k].x)+(PA[i].y-PB[k].y)*(PA[i].y-PB[k].y)<=4*R*R)
					cnt--;
			}
			ans+=cnt;
		}
		printf("%lld\n", ans);
	}
	return 0;
}
