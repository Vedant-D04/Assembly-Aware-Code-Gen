#include <cstdio>
#include <vector>
#include <cstring>

using namespace std;
const int MAXN = 100010;

int n, m;
bool mk[MAXN];
vector<int> G[MAXN];

int main(){
	scanf("%d%d", &n, &m);
	for(int i=1;i<=m;i++){
		int u, v;
		scanf("%d%d", &u, &v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	vector<int> C(1, 1);
	int ans = 0;
	while(true){
		ans++;
		vector<int> N;
		memset(mk, 0, sizeof(mk));
		bool flag = true;
		for(auto p:C)
			for(auto q:G[p])
				if(!mk[q]){
					N.push_back(q);
					mk[q] = true;
					flag = false;
				}
		if(flag) break;
		C = N;
		if(C.size() == n) printf("%d\n", ans), exit(0);
	}
	printf("-1\n");
	return 0;
}
