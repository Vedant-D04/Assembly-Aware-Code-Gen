#include <stdio.h>
#include <vector>
#include <set>
using namespace std;
vector<int> v[100005];
set<int> s[100005];
int main(){
	int n,m,u,v;
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;i++){
		scanf("%d%d",&u,&v);
		v[u].push_back(v);
		v[v].push_back(u);
	}
	int c=1;
	s[c].insert(1);
	while(s[c].size()<n){
		int nc=c+1;
		for(set<int>::iterator it=s[c].begin();it!=s[c].end();it++){
			for(int i=0;i<v[*it].size();i++){
				s[nc].insert(v[*it][i]);
			}
		}
		if(s[nc]==s[c]) {
			printf("-1");
			return 0;
		}
		c++;
	}
	printf("%d",c-1);
}
