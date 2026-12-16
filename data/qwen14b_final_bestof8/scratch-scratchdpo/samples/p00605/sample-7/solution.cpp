#include<cstdio>
#include<algorithm>
#define rep(i,n) for(int i=0;i<(n);i++)
#define repr(i,n) for(int i=(n)-1;i>=0;i--)
using namespace std;
int n,m;
int b[100][100];
int s[100];
int main(){
	while(scanf("%d%d",&n,&m),n+m){
		rep(i,m)scanf("%d",s+i);
		rep(i,n)rep(j,m)scanf("%d",b[i]+j);
		rep(i,m)s[i]*=1000;
		sort(s,s+m);
		repr(i,n){
			int tot=0;
			rep(j,m)tot+=b[i][j];
			sort(b[i],b[i]+m);
			repr(j,m){
				tot-=b[i][j];
				int pos=lower_bound(s,s+m,b[i][j])-s;
				if(pos<m)s[pos]=tot;
				else{puts("No");goto E;}
			}
		}
		puts("Yes");
E:;
	}
	return 0;
}
