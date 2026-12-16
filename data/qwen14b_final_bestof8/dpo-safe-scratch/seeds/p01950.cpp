#include <bits/stdc++.h>
using namespace std;

template<class T>
struct Edge{
	int from,to;
	T cost;
	Edge(int to,T cost) : to(to),cost(cost){}
	Edge(int from,int to,T cost) : from(from),to(to),cost(cost){}
	operator int() const noexcept { return to; }
};

template<class T>
using WeightedGraph = vector<vector<Edge<T>>>;
using Graph = vector<vector<int>>;
template<class T>
using Matrix = vector<vector<T>>;

template<class T = int>
vector<T> BFS(const Graph &G,int source = 0){
	vector<T> dist(G.size(),-1);
	queue<int> que;
	dist[source] = 0;
	que.push(source);
	for(T d = 0;;d++){
		int siz = que.size();
		if(siz == 0) break;
		for(int i = 0;i < siz;i++){
			int v = que.front();que.pop();
			for(int to : G[v]){
				if(dist[to] == -1){
					dist[to] = d + 1;
					que.push(to);
				}
			}
		}
	}
	return dist;
}

signed main(){
	const int INF = 1e+9;
	int n,m;
	cin >> n >> m;
	Graph G(n * 2);
	for(int i = 0;i < m;i++){
		int a,b;
		cin >> a >> b; a--;b--;
		G[a].emplace_back(b + n);
		G[b].emplace_back(a + n);
		G[a + n].emplace_back(b);
		G[b + n].emplace_back(a);
	}
	auto dist = BFS(G);
	int ans = 0;
	for(int i = 0;i < n;i++){
		if(dist[i] == -1 || dist[i + n] == -1) ans = INF;
		else ans = max(ans,max(dist[i],dist[i + n]) - 1);
	}
	if(ans == INF) cout << -1 << '\n';
	else cout << ans << '\n';
}
