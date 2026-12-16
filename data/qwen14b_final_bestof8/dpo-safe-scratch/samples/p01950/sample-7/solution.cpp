#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;

int main(){
    int N,M;
    cin >> N >> M;
    
    vector<unordered_set<int>> graph(N);
    for(int i=0;i<M;++i){
        int u,v;
        cin >> u >> v;
        --u;--v;
        graph[u].insert(v);
        graph[v].insert(u);
    }
    
    unordered_set<int> seen;
    unordered_set<int> curr={0};
    int step=0;
    vector<vector<int>> history;
    while(seen.size()!=N){
        unordered_set<int> next;
        for(auto &x:curr){
            for(auto &y:graph[x]){
                next.insert(y);
            }
        }
        history.push_back(vector<int>(begin(next),end(next)));
        sort(begin(history.back()),end(history.back()));
        for(int i=0;i+1<history.size();++i){
            if(history[i]==history.back()){
                cout << "-1\n";
                return 0;
            }
        }
        ++step;
        curr=next;
        for(auto &x:curr){
            seen.insert(x);
        }
    }
    cout << step-1 << "\n";
}
