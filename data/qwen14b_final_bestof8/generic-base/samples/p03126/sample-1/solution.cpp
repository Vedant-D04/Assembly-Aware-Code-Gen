#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, M;
    cin >> N >> M;
    vector<int> foods(M + 1, N);
    for(int i = 0; i < N; ++i){
        int K;
        cin >> K;
        while(K--){
            int food;
            cin >> food;
            foods[food]--;
        }
    }
    int result = 0;
    for(int i = 1; i <= M; ++i){
        if(foods[i] == 0) result++;
    }
    cout << result;
}
