#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    bool liked_by_all[M + 1] = {true};
    for(int i = 0; i < N; ++i){
        int K;
        cin >> K;
        bool liked_by_person[M + 1] = {false};
        for(int j = 0; j < K; ++j){
            int food;
            cin >> food;
            liked_by_person[food] = true;
        }
        for(int j = 1; j <= M; ++j){
            if(liked_by_all[j] && !liked_by_person[j]){
                liked_by_all[j] = false;
            }
        }
    }

    int count = 0;
    for(int i = 1; i <= M; ++i){
        if(liked_by_all[i]) ++count;
    }

    cout << count << '\n';
}
