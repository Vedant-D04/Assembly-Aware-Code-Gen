#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<string> board(N);
    for(auto &s:board) cin >> s;
    int cnt = 0;
    for(int A = 0; A < N; ++A){
        for(int B = 0; B < N; ++B){
            bool good = true;
            for(int i = 0; i < N && good; ++i){
                for(int j = 0; j < N && good; ++j){
                    if(board[(i+A)%N][(j+B)%N] != board[(j+A)%N][(i+B)%N]){
                        good = false;
                    }
                }
            }
            if(good) ++cnt;
        }
    }
    cout << cnt << '\n';
}
