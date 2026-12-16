#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
int n;
ll h,w;
ll ans[10];
struct P{
	ll x,y;
	bool operator<(const P &t)const{
		return x!=t.x?x<t.x:y<t.y;
	}
}p[100005];
ll f(ll x,ll y){
	ll res=0;
	ll L=max(1LL,x-1);
	ll R=min(h,x+1);
	ll U=max(1LL,y-1);
	ll D=min(w,y+1);
	res=(R-L+1)*(D-U+1);
	return res;
}
int main(){
	scanf("%lld%lld%d",&h,&w,&n);
	for(int i=1;i<=n;i++)scanf("%lld%lld",&p[i].x,&p[i].y);
	sort(p+1,p+1+n);
	ll L=1,R=1;
	for(int i=1;i<=n;i++){
		ll dx=p[i].x-p[i-1].x;
		ll dy=p[i].y-p[i-1].y;
		if(dx==0){
			if(dy<3){
				ll tmp=dy;
				ans[tmp]++;
			}
			else{
				ll tmp=3;
				ans[tmp]++;
				ll num=(dy-3)/3;
				if(num>0){
					ll res=f(p[i-1].x,p[i-1].y);
					ans[tmp]+=num*res;
				}
				tmp+=(dy-3)%3;
				ans[tmp]++;
			}
		}
		else if(dy==0){
			if(dx<3){
				ll tmp=dx;
				ans[tmp]++;
			}
			else{
				ll tmp=3;
				ans[tmp]++;
				ll num=(dx-3)/3;
				if(num>0){
					ll res=f(p[i-1].x,p[i-1].y);
					ans[tmp]+=num*res;
				}
				tmp+=(dx-3)%3;
				ans[tmp]++;
			}
		}
		else{
			ll tmp=1;
			ans[tmp]++;
			ll num=min((dx-1)/3,(dy-1)/3);
			if(num>0){
				ll res=f(p[i-1].x,p[i-1].y);
				ans[tmp]+=num*res;
			}
			tmp+=(dx-1)%3+((dy-1)%3)*3;
			ans[tmp]++;
		}
	}
	for(int i=1;i<=n;i++){
		ans[0]+=(h-p[i].x+1)*(w-p[i].y+1);
	}
	for(int i=1;i<=n;i++){
		ans[0]-=f(p[i].x,p[i].y);
	}
	for(int i=0;i<=9;i++)printf("%lld\n",ans[i]);
	return 0;
}
