#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long H, W, N;
    cin >> H >> W >> N;
    
    long long sr, sc;
    cin >> sr >> sc;
    
    string S, T;
    cin >> S >> T;

    for(long long i = 0; i < N; ++i){
        // Takahashi's turn
        char tak_move = S[i];
        long long tr = sr, tc = sc;
        if(tak_move == 'L') --tc;
        else if(tak_move == 'R') ++tc;
        else if(tak_move == 'U') --tr;
        else if(tak_move == 'D') ++tr;
        
        // Check if Takahashi can remove the piece
        if(tr <= 0 || tr > H || tc <= 0 || tc > W){
            cout << "NO\n";
            return 0;
        }
        
        // Aoki's turn
        char aok_move = T[i];
        long long ar = tr, ac = tc;
        if(aok_move == 'L') --ac;
        else if(aok_move == 'R') ++ac;
        else if(aok_move == 'U') --ar;
        else if(aok_move == 'D') ++ar;
        
        // Update the piece's position
        sr = ar;
        sc = ac;
        
        // Check if Aoki keeps the piece on the board
        if(sr <= 0 || sr > H || sc <= 0 || sc > W){
            cout << "YES\n";
            return 0;
        }
    }

    // If the loop completes without removing the piece
    cout << "YES\n";
    return 0;
}
