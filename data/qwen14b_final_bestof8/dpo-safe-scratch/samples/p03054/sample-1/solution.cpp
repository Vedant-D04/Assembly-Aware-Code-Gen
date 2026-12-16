#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;
    
    bool canWin = false;
    for(int i = 0; i < N; ++i){
        if(S[i] == 'U' && sr > 1 && T[i] != 'D'){
            canWin = true;
            break;
        }
        else if(S[i] == 'D' && sr < H && T[i] != 'U'){
            canWin = true;
            break;
        }
        else if(S[i] == 'L' && sc > 1 && T[i] != 'R'){
            canWin = true;
            break;
        }
        else if(S[i] == 'R' && sc < W && T[i] != 'L'){
            canWin = true;
            break;
        }
    }
    
    if(canWin){
        cout << "YES" << endl;
    }
    else{
        cout << "NO" << endl;
    }
    
    return 0;
}
