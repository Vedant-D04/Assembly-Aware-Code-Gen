#include <bits/stdc++.h>
using namespace std;

int main(){
    int N;
    cin >> N;
    vector<string> S(N);
    for(int i=0;i<N;i++) cin >> S[i];
    
    auto check=[&](int A,int B){
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                if(S[(i+A)%N][(j+B)%N]!=S[(j+A)%N][(i+B)%N]){
                    return false;
                }
            }
        }
        return true;
    };
    
    int cnt=0;
    for(int A=0;A<N;A++){
        for(int B=0;B<N;B++){
            if(check(A,B)){
                cnt++;
            }
        }
    }
    cout << cnt;
}
