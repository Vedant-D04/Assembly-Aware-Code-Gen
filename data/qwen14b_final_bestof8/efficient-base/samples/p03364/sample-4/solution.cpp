#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<string> board(N);
    for(auto &s: board){
        cin >> s;
    }

    int ans = 0;
    for(int A = 0; A < N; ++A){
        for(int B = 0; B < N; ++B){
            bool valid = true;
            for(int i = 0; i < N; ++i){
                for(int j = 0; j < N; ++j){
                    if(board[(i + A) % N][(j + B) % N] != board[(j + A) % N][(i + B) % N]){
                        valid = false;
                        break;
                    }
                }
                if(!valid) break;
            }
            if(valid) ans++;
        }
    }

    cout << ans << '\n';
}
