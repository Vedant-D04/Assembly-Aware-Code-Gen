#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<bool> food(M + 1, true);
    
    for(int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        vector<bool> likes(M + 1, false);
        
        for(int j = 0; j < K; ++j) {
            int food_id;
            cin >> food_id;
            likes[food_id] = true;
        }
        
        for(int j = 1; j <= M; ++j) {
            food[j] &= likes[j];
        }
    }
    
    int count = 0;
    for(int i = 1; i <= M; ++i) {
        if(food[i]) ++count;
    }
    
    cout << count << endl;
    
    return 0;
}
