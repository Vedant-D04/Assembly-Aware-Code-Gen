#include <cstdio>
#include <algorithm>
#define REP(i,n) for(int i=0;i<(n);i++)
#define FOR(i,a,b) for(int i=(a);i<=(b);i++)
typedef long long ll;
using namespace std;
ll h,w,n,cnt[10];
int main(){
  scanf("%lld%lld%lld",&h,&w,&n);
  if(n==0){
    ll tmp=h-2;
    tmp*=w-2;
    FOR(j,0,9){
      if(j!=3) cnt[j]=tmp;
    }
  }else{
    ll x[n],y[n];
    REP(i,n){
      scanf("%lld%lld",x+i,y+i);
      x[i]--; y[i]--;
    }
    sort(x,x+n); sort(y,y+n);
    FOR(j,0,9){
      ll res=0;
      REP(i,n){
        if(x[i]-1<0) continue;
        if(y[i]-1<0) continue;
        if(x[i]+1>=h) continue;
        if(y[i]+1>=w) continue;
        ll tmp=1;
        FOR(k,0,j){
          int idx=lower_bound(x,x+n,x[i]-k-1)-x;
          tmp*=(idx-i);
          idx=upper_bound(x,x+n,x[i]+k)-x;
          tmp*=(n-idx);
          idx=lower_bound(y,y+n,y[i]-k-1)-y;
          tmp*=(idx-i);
          idx=upper_bound(y,y+n,y[i]+k)-y;
          tmp*=(n-idx);
        }
        res+=tmp;
      }
      cnt[j]=res;
    }
  }
  REP(j,10) printf("%lld\n",cnt[j]);
}
