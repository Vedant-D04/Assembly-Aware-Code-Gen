#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int lcm = (N * M) / __gcd(N, M);

    vector<int> period_S(N), period_T(M);
    for(int i = 0; i < N; ++i){
        period_S[i] = (lcm / N) % N;
    }
    for(int i = 0; i < M; ++i){
        period_T[i] = (lcm / M) % M;
    }

    vector<int> freq(26, 0);
    for(int i = 0; i < lcm; ++i){
        int idx_S = i % N;
        int idx_T = i % M;
        freq[S[idx_S] - 'a']++;
        freq[T[idx_T] - 'a']--;
    }

    bool possible = true;
    for(int f : freq){
        if(f != 0){
            possible = false;
            break;
        }
    }

    if(!possible){
        cout << -1 << '\n';
    }
    else{
        cout << lcm << '\n';
    }

    return 0;
}
