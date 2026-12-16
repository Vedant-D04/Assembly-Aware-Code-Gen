#include <iostream>
#include <vector>
using namespace std;

int main(){
    int N;
    cin >> N;
    vector<vector<char>> board(N, vector<char>(N));
    for(int i=0;i<N;i++){
        string s;
        cin >> s;
        for(int j=0;j<N;j++){
            board[i][j] = s[j];
        }
    }
    
    int ans = 0;
    for(int A=0;A<N;A++){
        for(int B=0;B<N;B++){
            bool flag = true;
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++){
                    if(board[(i+A)%N][(j+B)%N] != board[(j+A)%N][(i+B)%N]){
                        flag = false;
                        break;
                    }
                }
                if(!flag)break;
            }
            if(flag)ans++;
        }
    }
    cout << ans << endl;
    return 0;
}
