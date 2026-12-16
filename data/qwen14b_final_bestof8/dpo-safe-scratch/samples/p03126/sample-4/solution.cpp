#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    int N,M;
    cin >> N >> M;
    vector<vector<int>> foods(N, vector<int>());
    for(int i=0;i<N;++i){
        int K;
        cin >> K;
        foods[i] = vector<int>(K);
        for(int j=0;j<K;++j) cin >> foods[i][j];
        sort(foods[i].begin(), foods[i].end());
    }
    vector<int> common_food(M+1, 0);
    for(int i=0;i<N;++i){
        for(int j=0;j<foods[i].size();++j){
            common_food[foods[i][j]]++;
        }
    }
    int ans = 0;
    for(int i=1;i<=M;++i){
        if(common_food[i] == N) ans++;
    }
    cout << ans << endl;
    return 0;
}
