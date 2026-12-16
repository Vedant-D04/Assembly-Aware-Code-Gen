#include <iostream>
#include <vector>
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
    
    // Calculate the net movement for each direction
    long long netL = 0, netR = 0, netU = 0, netD = 0;
    for(int i = 0; i < N; ++i){
        if(S[i] == 'L') netL++;
        else if(S[i] == 'R') netR++;
        else if(S[i] == 'U') netU++;
        else if(S[i] == 'D') netD++;
        
        if(T[i] == 'L') netL--;
        else if(T[i] == 'R') netR--;
        else if(T[i] == 'U') netU--;
        else if(T[i] == 'D') netD--;
    }
    
    // Check if the piece can be removed by Takahashi
    if(netL > sc - 1 || netR > W - sc || netU > sr - 1 || netD > H - sr){
        cout << "YES\n";
    }else{
        cout << "NO\n";
    }
    
    return 0;
}
