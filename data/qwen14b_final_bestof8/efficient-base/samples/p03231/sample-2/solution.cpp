#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int LCM = lcm(N, M);
    if(S != T.substr(0, N) || T != S.substr(0, M)){
        cout << "-1\n";
        return 0;
    }

    string candidate(LCM, ' ');
    for(int i = 0; i < N; ++i){
        candidate[i * (LCM / N)] = S[i];
    }
    for(int i = 0; i < M; ++i){
        candidate[i * (LCM / M)] = T[i];
    }

    bool valid = true;
    for(int i = 0; i < LCM; ++i){
        if(candidate[i] == ' ') continue;
        if(i % (LCM / N) < N && candidate[i] != S[i % (LCM / N)]){
            valid = false;
            break;
        }
        if(i % (LCM / M) < M && candidate[i] != T[i % (LCM / M)]){
            valid = false;
            break;
        }
    }

    if(valid){
        cout << LCM << "\n";
    } else {
        cout << "-1\n";
    }

    return 0;
}
