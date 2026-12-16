#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Simulate the game
    for(int i = 0; i < N; ++i){
        // Takahashi's turn
        int tr = sr, tc = sc;
        if(S[i] == 'L') --tc;
        else if(S[i] == 'R') ++tc;
        else if(S[i] == 'U') --tr;
        else if(S[i] == 'D') ++tr;

        // Check if piece is out of bounds
        if(tr < 1 || tr > H || tc < 1 || tc > W){
            cout << "NO\n";
            return 0;
        }

        // Aoki's turn
        if(T[i] == 'L') --tc;
        else if(T[i] == 'R') ++tc;
        else if(T[i] == 'U') --tr;
        else if(T[i] == 'D') ++tr;

        // Check if piece is out of bounds
        if(tr < 1 || tr > H || tc < 1 || tc > W){
            cout << "NO\n";
            return 0;
        }

        // Update position
        sr = tr;
        sc = tc;
    }

    // If we reach here, piece is still on the grid
    cout << "YES\n";
    return 0;
}
