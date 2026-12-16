#include <cstdio>
#include <vector>
#include <set>

using namespace std;

int n,m;
vector<int> g[100005];
set<int> s,t;

int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}
	s.insert(1);
	t=s;
	int cnt=0;
	while(true){
		set<int> tmp;
		for(auto it=s.begin();it!=s.end();it++){
			for(int j=0;j<g[*it].size();j++){
				tmp.insert(g[*it][j]);
			}
		}
		if(tmp==t){
			printf("-1");
			return 0;
		}
		cnt++;
		if(tmp.size()==n){
			printf("%d",cnt);
			return 0;
		}
		t=tmp;
		s=tmp;
	}
}
