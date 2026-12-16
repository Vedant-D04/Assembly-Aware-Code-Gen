#include <bits/stdc++.h>
using namespace std;

int main(){
    int N;
    cin >> N;
    vector<string> S(N);
    for(int i=0;i<N;i++) cin >> S[i];
    
    int ans = 0;
    for(int A=0;A<N;A++){
        for(int B=0;B<N;B++){
            bool good = true;
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++){
                    if(S[(i+A)%N][(j+B)%N] != S[(j+A)%N][(i+B)%N]){
                        good = false;
                        break;
                    }
                }
                if(!good) break;
            }
            if(good) ans++;
        }
    }
    cout << ans;
}
