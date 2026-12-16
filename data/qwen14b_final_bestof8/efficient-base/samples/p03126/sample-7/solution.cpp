#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> likes(M + 1, N);

    for(int i = 0; i < N; ++i){
        int K;
        cin >> K;
        while(K--){
            int food;
            cin >> food;
            --likes[food];
        }
    }

    int result = 0;
    for(int i = 1; i <= M; ++i){
        if(likes[i] == 0){
            ++result;
        }
    }

    cout << result << '\n';
    return 0;
}
